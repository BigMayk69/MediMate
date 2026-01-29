#pragma once

#include <string>
#include <vector>
#include <map>
#include "conflict.hpp"

namespace medicore {

class Rule {
public:
    Rule(const std::string& id, const std::string& description);
    Rule(const std::string& id, const std::string& description, 
         ConflictSeverity severity, const std::vector<std::string>& medicines);
    ~Rule();

    std::string getId() const;
    std::string getDescription() const;
    ConflictSeverity getSeverity() const;
    const std::vector<std::string>& getAffectedMedicines() const;
    bool evaluate(const std::map<std::string, std::string>& context) const;
    
    void setMaxDailyDose(double dose, const std::string& unit);
    bool hasMaxDailyDose() const;
    double getMaxDailyDose() const;

private:
    std::string id;
    std::string description;
    ConflictSeverity severity = ConflictSeverity::MEDIUM;
    std::vector<std::string> affectedMedicines;
    double maxDailyDose = 0.0;
    std::string doseUnit = "mg";
};

class RuleEngine {
public:
    RuleEngine();
    ~RuleEngine();

    void loadRules(const std::string& filePath);
    std::vector<Rule> getApplicableRules(const std::map<std::string, std::string>& context);
    const std::vector<Rule>& getAllRules() const;
    size_t getRuleCount() const;

private:
    std::vector<Rule> rules;
};

} // namespace medicore
