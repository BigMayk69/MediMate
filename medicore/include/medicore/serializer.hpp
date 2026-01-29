#pragma once

#include <string>
#include <vector>
#include <nlohmann/json.hpp>

namespace medicore {

class Prescription;
class Medicine;
class Dosage;
class ConflictResult;
class Conflict;

using json = nlohmann::json;

class Serializer {
public:
    struct MedicineRequest {
        std::string id;
        std::string name;
        double dosageAmount = 0;
        std::string dosageUnit = "mg";
        int frequency = 1;
    };

    // Prescription serialization
    static json toJson(const Prescription& prescription);
    static Prescription fromJson(const json& j);

    // Medicine serialization
    static json toJson(const Medicine& medicine);

    // Dosage serialization
    static json toJson(const Dosage& dosage);

    // Conflict result serialization
    static json toJson(const ConflictResult& result);
    static json toJson(const Conflict& conflict);

    // PrescriptionRequest deserialization (from API)
    struct PrescriptionRequest {
        std::string patientId;
        std::vector<MedicineRequest> medicines;
    };

    static PrescriptionRequest parseValidationRequest(const std::string& jsonStr);
};

} // namespace medicore
