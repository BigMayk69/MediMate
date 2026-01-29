#include <stdexcept>
#include <nlohmann/json.hpp>
#include "medicore/serializer.hpp"
#include "medicore/prescription.hpp"
#include "medicore/conflict.hpp"
#include "medicore/medicine.hpp"
#include "medicore/dosage.hpp"

using json = nlohmann::json;

namespace medicore {

json Serializer::toJson(const Prescription& prescription) {
    json j;
    j["patientId"] = prescription.getPatientId();
    j["medicineCount"] = prescription.getMedicineCount();
    
    json medicines = json::array();
    const auto& meds = prescription.getMedicines();
    for (const auto& med : meds) {
        medicines.push_back(toJson(med));
    }
    j["medicines"] = medicines;
    
    return j;
}

json Serializer::toJson(const Medicine& medicine) {
    json j;
    j["id"] = medicine.getId();
    j["name"] = medicine.getName();
    j["dosage"] = toJson(medicine.getDosage());
    return j;
}

json Serializer::toJson(const Dosage& dosage) {
    json j;
    j["amount"] = dosage.getAmount();
    j["unit"] = dosage.getUnit();
    j["frequency"] = dosage.getFrequency();
    j["dailyAmount"] = dosage.getDailyAmount();
    return j;
}

json Serializer::toJson(const ConflictResult& result) {
    json j;
    j["hasConflicts"] = result.hasConflicts();
    j["conflictCount"] = result.getConflictCount();
    j["hasCritical"] = result.hasCriticalConflicts();
    
    json conflicts = json::array();
    const auto& conflictList = result.getConflicts();
    for (const auto& conflict : conflictList) {
        conflicts.push_back(toJson(conflict));
    }
    j["conflicts"] = conflicts;
    
    return j;
}

json Serializer::toJson(const Conflict& conflict) {
    json j;
    j["severity"] = conflict.getSeverityString();
    j["description"] = conflict.getDescription();
    
    json medicines = json::array();
    const auto& medIds = conflict.getMedicineIds();
    for (const auto& id : medIds) {
        medicines.push_back(id);
    }
    j["medicines"] = medicines;
    
    return j;
}

Prescription Serializer::fromJson(const json& j) {
    Prescription prescription;
    
    if (j.contains("patientId")) {
        prescription.setPatientId(j["patientId"].get<std::string>());
    }
    
    if (j.contains("medicines") && j["medicines"].is_array()) {
        // Note: Medicine objects would need to be created from the JSON
        // This is a simplified implementation
    }
    
    return prescription;
}

Serializer::PrescriptionRequest Serializer::parseValidationRequest(const std::string& jsonStr) {
    try {
        json j = json::parse(jsonStr);
        PrescriptionRequest request;
        
        if (j.contains("patientId")) {
            request.patientId = j["patientId"].get<std::string>();
        }
        
        if (j.contains("medicines") && j["medicines"].is_array()) {
            for (const auto& med : j["medicines"]) {
                MedicineRequest medReq;
                if (med.contains("id")) {
                    medReq.id = med["id"].get<std::string>();
                }
                if (med.contains("name")) {
                    medReq.name = med["name"].get<std::string>();
                }
                if (med.contains("dosage")) {
                    const auto& dosage = med["dosage"];
                    if (dosage.contains("amount")) {
                        medReq.dosageAmount = dosage["amount"].get<double>();
                    }
                    if (dosage.contains("unit")) {
                        medReq.dosageUnit = dosage["unit"].get<std::string>();
                    }
                    if (dosage.contains("frequency")) {
                        medReq.dosageFrequency = dosage["frequency"].get<int>();
                    }
                }
                request.medicines.push_back(medReq);
            }
        }
        
        return request;
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("JSON parse error: ") + e.what());
    }
}

} // namespace medicore
