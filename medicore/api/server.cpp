#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <memory>
#include <thread>
#include <httplib.h>
#include "medicore/engine.hpp"
#include "medicore/serializer.hpp"
#include "medicore/prescription.hpp"
#include "medicore/medicine.hpp"
#include "medicore/dosage.hpp"
#include "medicore/conflict.hpp"

using json = nlohmann::json;

namespace medicore {
namespace api {

class HTTPServer {
private:
    std::unique_ptr<httplib::Server> server;
    Engine engine;
    int port;

public:
    HTTPServer(int port = 8080) : port(port), engine() {
        server = std::make_unique<httplib::Server>();
    }

    void registerRoutes() {
        // Health check endpoint
        server->Get("/api/health", [](const httplib::Request&, httplib::Response& res) {
            json response;
            response["status"] = "healthy";
            response["version"] = "1.0.0";
            response["timestamp"] = std::time(nullptr);
            res.set_content(response.dump(), "application/json");
            res.status = 200;
        });

        // Prescription validation endpoint
        server->Post("/api/prescription/validate", 
            [this](const httplib::Request& req, httplib::Response& res) {
            try {
                // Parse incoming request
                Serializer::PrescriptionRequest request = Serializer::parseValidationRequest(req.body);
                
                // Build prescription from request
                Prescription prescription;
                prescription.setPatientId(request.patientId);
                
                for (const auto& medReq : request.medicines) {
                    Medicine medicine(medReq.id, medReq.name);
                    Dosage dosage(medReq.dosageAmount, medReq.dosageUnit, medReq.frequency);
                    medicine.setDosage(dosage);
                    prescription.addMedicine(medicine);
                }
                
                // Validate prescription
                ConflictResult result = engine.validatePrescription(prescription);
                
                // Serialize response
                json response = Serializer::toJson(result);
                res.set_content(response.dump(), "application/json");
                res.status = 200;
            } catch (const std::exception& e) {
                json error;
                error["error"] = e.what();
                error["status"] = "validation_error";
                res.set_content(error.dump(), "application/json");
                res.status = 400;
            }
        });

        // Prescription creation endpoint
        server->Post("/api/prescription/create", 
            [this](const httplib::Request& req, httplib::Response& res) {
            try {
                Serializer::PrescriptionRequest request = Serializer::parseValidationRequest(req.body);
                
                // First validate
                Prescription prescription;
                prescription.setPatientId(request.patientId);
                
                for (const auto& medReq : request.medicines) {
                    Medicine medicine(medReq.id, medReq.name);
                    Dosage dosage(medReq.dosageAmount, medReq.dosageUnit, medReq.frequency);
                    medicine.setDosage(dosage);
                    prescription.addMedicine(medicine);
                }
                
                ConflictResult validationResult = engine.validatePrescription(prescription);
                
                if (validationResult.hasCriticalConflicts()) {
                    json error;
                    error["error"] = "Cannot create prescription with critical conflicts";
                    error["conflicts"] = Serializer::toJson(validationResult);
                    res.set_content(error.dump(), "application/json");
                    res.status = 409;
                } else {
                    json response;
                    response["success"] = true;
                    response["patientId"] = request.patientId;
                    response["medicines"] = Serializer::toJson(prescription)["medicines"];
                    response["warnings"] = Serializer::toJson(validationResult);
                    res.set_content(response.dump(), "application/json");
                    res.status = 201;
                }
            } catch (const std::exception& e) {
                json error;
                error["error"] = e.what();
                error["status"] = "creation_error";
                res.set_content(error.dump(), "application/json");
                res.status = 400;
            }
        });
    }

    void start() {
        std::cout << "========================================" << std::endl;
        std::cout << "      MediCore Health Engine v1.0      " << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << std::endl;
        
        registerRoutes();
        
        std::cout << "MediCore API Server starting on port " << port << "..." << std::endl;
        std::cout << "\nAvailable endpoints:" << std::endl;
        std::cout << "  GET    /api/health" << std::endl;
        std::cout << "  POST   /api/prescription/validate" << std::endl;
        std::cout << "  POST   /api/prescription/create" << std::endl;
        std::cout << "\nServer ready! Listening on http://0.0.0.0:" << port << std::endl;
        std::cout << "Press Ctrl+C to stop." << std::endl;
        std::cout << std::endl;
        
        server->listen("0.0.0.0", port);
    }

    void stop() {
        server->stop();
    }
};

} // namespace api
} // namespace medicore

int main(int argc, char* argv[]) {
    int port = 8080;
    
    if (argc > 1) {
        port = std::stoi(argv[1]);
    }
    
    medicore::api::HTTPServer httpServer(port);
    httpServer.start();
    
    return 0;
}
