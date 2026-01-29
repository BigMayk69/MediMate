#include "medicore/rules.hpp"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cctype>

namespace medicore {

// Simple JSON-like parsing (basic implementation)
static std::string toLower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return result;
}

Rule::Rule(const std::string& id, const std::string& description)
    : id(id), description(description), severity(ConflictSeverity::MEDIUM) {}

Rule::Rule(const std::string& id, const std::string& description, 
           ConflictSeverity severity, const std::vector<std::string>& medicines)
    : id(id), description(description), severity(severity), 
      affectedMedicines(medicines) {}

Rule::~Rule() = default;

std::string Rule::getId() const {
    return id;
}

std::string Rule::getDescription() const {
    return description;
}

ConflictSeverity Rule::getSeverity() const {
    return severity;
}

const std::vector<std::string>& Rule::getAffectedMedicines() const {
    return affectedMedicines;
}

void Rule::setMaxDailyDose(double dose, const std::string& unit) {
    maxDailyDose = dose;
    doseUnit = unit;
}

bool Rule::hasMaxDailyDose() const {
    return maxDailyDose > 0;
}

double Rule::getMaxDailyDose() const {
    return maxDailyDose;
}

bool Rule::evaluate(const std::map<std::string, std::string>& context) const {
    // Check if all affected medicines are present in context
    for (const auto& medicine : affectedMedicines) {
        auto it = context.find("medicine");
        if (it != context.end() && toLower(it->second) == toLower(medicine)) {
            return true;
        }
    }
    return false;
}

RuleEngine::RuleEngine() = default;

RuleEngine::~RuleEngine() = default;

void RuleEngine::loadRules(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        return; // Silently fail for now
    }

    // Basic JSON parsing - parse the rules array
    std::string line;
    std::string currentId, currentName, currentDesc, currentSeverity;
    std::vector<std::string> medicines;
    double maxDose = 0;
    std::string doseUnit;
    bool inRule = false;

    while (std::getline(file, line)) {
        // Remove whitespace
        line.erase(0, line.find_first_not_of(" \t"));
        
        if (line.find("{") != std::string::npos && inRule == false) {
            inRule = true;
            currentId.clear();
            currentName.clear();
            currentDesc.clear();
            currentSeverity.clear();
            medicines.clear();
            maxDose = 0;
        }
        
        if (line.find("\"id\"") != std::string::npos) {
            size_t start = line.find(":") + 1;
            size_t first = line.find("\"", start);
            size_t last = line.find("\"", first + 1);
            if (first != std::string::npos && last != std::string::npos) {
                currentId = line.substr(first + 1, last - first - 1);
            }
        }
        
        if (line.find("\"description\"") != std::string::npos) {
            size_t start = line.find(":") + 1;
            size_t first = line.find("\"", start);
            size_t last = line.find("\"", first + 1);
            if (first != std::string::npos && last != std::string::npos) {
                currentDesc = line.substr(first + 1, last - first - 1);
            }
        }
        
        if (line.find("\"severity\"") != std::string::npos) {
            size_t start = line.find(":") + 1;
            size_t first = line.find("\"", start);
            size_t last = line.find("\"", first + 1);
            if (first != std::string::npos && last != std::string::npos) {
                currentSeverity = line.substr(first + 1, last - first - 1);
            }
        }
        
        if (line.find("\"medicines\"") != std::string::npos) {
            // Extract array of medicines
            size_t start = line.find("[");
            size_t end = line.find("]");
            if (start != std::string::npos && end != std::string::npos) {
                std::string medList = line.substr(start + 1, end - start - 1);
                std::stringstream ss(medList);
                std::string med;
                while (std::getline(ss, med, ',')) {
                    med.erase(0, med.find_first_not_of(" \t\""));
                    med.erase(med.find_last_not_of(" \t\"") + 1);
                    if (!med.empty()) {
                        medicines.push_back(med);
                    }
                }
            }
        }
        
        if (line.find("\"maxDailyDose\"") != std::string::npos) {
            size_t start = line.find(":") + 1;
            size_t end = line.find_first_of(",}", start);
            if (start != std::string::npos) {
                std::string doseStr = line.substr(start, end - start);
                doseStr.erase(0, doseStr.find_first_not_of(" \t"));
                maxDose = std::stod(doseStr);
                doseUnit = "mg"; // Default unit
            }
        }
        
        if (line.find("}") != std::string::npos && inRule) {
            if (!currentId.empty() && !currentDesc.empty()) {
                ConflictSeverity sev = ConflictSeverity::MEDIUM;
                if (currentSeverity == "HIGH") sev = ConflictSeverity::HIGH;
                else if (currentSeverity == "CRITICAL") sev = ConflictSeverity::CRITICAL;
                else if (currentSeverity == "LOW") sev = ConflictSeverity::LOW;
                
                Rule rule(currentId, currentDesc, sev, medicines);
                if (maxDose > 0) {
                    rule.setMaxDailyDose(maxDose, doseUnit);
                }
                rules.push_back(rule);
            }
            inRule = false;
        }
    }
}

std::vector<Rule> RuleEngine::getApplicableRules(const std::map<std::string, std::string>& context) {
    std::vector<Rule> applicable;
    for (const auto& rule : rules) {
        if (rule.evaluate(context)) {
            applicable.push_back(rule);
        }
    }
    return applicable;
}

const std::vector<Rule>& RuleEngine::getAllRules() const {
    return rules;
}

size_t RuleEngine::getRuleCount() const {
    return rules.size();
}

} // namespace medicore
