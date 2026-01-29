#include "medicore/engine.hpp"
#include "medicore/prescription.hpp"
#include "medicore/conflict.hpp"
#include "medicore/rules.hpp"
#include <algorithm>
#include <map>

namespace medicore {

class Engine::Impl {
public:
    bool initialized = false;
    RuleEngine ruleEngine;
    
    // Check for drug interactions
    void checkDrugInteractions(const Prescription& prescription, ConflictResult& result) {
        const auto& medicines = prescription.getMedicines();
        
        // Check pairwise interactions
        for (size_t i = 0; i < medicines.size(); i++) {
            for (size_t j = i + 1; j < medicines.size(); j++) {
                checkInteractionPair(medicines[i], medicines[j], result);
            }
        }
    }
    
    void checkInteractionPair(const Medicine& med1, const Medicine& med2, ConflictResult& result) {
        std::string name1 = med1.getNormalizedName();
        std::string name2 = med2.getNormalizedName();
        
        // Check against loaded rules
        for (const auto& rule : ruleEngine.getAllRules()) {
            const auto& affected = rule.getAffectedMedicines();
            if (affected.size() >= 2) {
                std::string rule1 = affected[0];
                std::string rule2 = affected[1];
                
                std::transform(rule1.begin(), rule1.end(), rule1.begin(), ::tolower);
                std::transform(rule2.begin(), rule2.end(), rule2.begin(), ::tolower);
                
                if ((name1 == rule1 && name2 == rule2) || 
                    (name1 == rule2 && name2 == rule1)) {
                    std::vector<std::string> ids = {med1.getId(), med2.getId()};
                    Conflict conflict(rule.getDescription(), rule.getSeverity(), ids);
                    result.addConflict(conflict);
                }
            }
        }
    }
    
    // Check dosage limits
    void checkDosageLimits(const Prescription& prescription, ConflictResult& result) {
        for (const auto& medicine : prescription.getMedicines()) {
            std::string medName = medicine.getNormalizedName();
            
            // Check against rules with max daily dose
            for (const auto& rule : ruleEngine.getAllRules()) {
                if (rule.hasMaxDailyDose() && !rule.getAffectedMedicines().empty()) {
                    std::string ruleMed = rule.getAffectedMedicines()[0];
                    std::transform(ruleMed.begin(), ruleMed.end(), ruleMed.begin(), ::tolower);
                    
                    if (medName == ruleMed) {
                        double dailyDose = medicine.getDosage().getDailyAmount();
                        double maxDose = rule.getMaxDailyDose();
                        
                        if (dailyDose > maxDose) {
                            std::string desc = "Dosage exceeds maximum: " +
                                                std::to_string(static_cast<int>(dailyDose)) +
                                                medicine.getDosage().getUnit() +
                                                " exceeds limit of " +
                                                std::to_string(static_cast<int>(maxDose)) +
                                                medicine.getDosage().getUnit() +
                                                " per day";
                            std::vector<std::string> ids = {medicine.getId()};
                            Conflict conflict(desc, rule.getSeverity(), ids);
                            result.addConflict(conflict);
                        }
                    }
                }
            }
        }
    }
};

Engine::Engine() : pImpl(std::make_unique<Impl>()) {}

Engine::~Engine() = default;

bool Engine::initialize() {
    pImpl->initialized = true;
    return true;
}

ConflictResult Engine::validatePrescription(const Prescription& prescription) {
    ConflictResult result;
    
    if (!pImpl->initialized) {
        Conflict error("Engine not initialized", ConflictSeverity::CRITICAL);
        result.addConflict(error);
        return result;
    }
    
    // Validate prescription has medicines
    if (prescription.getMedicineCount() == 0) {
        Conflict warning("Prescription has no medicines", ConflictSeverity::LOW);
        result.addConflict(warning);
        return result;
    }
    
    // Check for drug interactions
    pImpl->checkDrugInteractions(prescription, result);
    
    // Check dosage limits
    pImpl->checkDosageLimits(prescription, result);
    
    return result;
}

void Engine::loadRules(const std::string& rulesPath) {
    pImpl->ruleEngine.loadRules(rulesPath);
}

size_t Engine::getRuleCount() const {
    return pImpl->ruleEngine.getRuleCount();
}

} // namespace medicore
