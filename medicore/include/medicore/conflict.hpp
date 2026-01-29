#pragma once

#include <string>
#include <vector>

namespace medicore {

enum class ConflictSeverity {
    NONE,
    LOW,
    MEDIUM,
    HIGH,
    CRITICAL
};

class Conflict {
public:
    Conflict(const std::string& description, ConflictSeverity severity);
    Conflict(const std::string& description, ConflictSeverity severity,
             const std::vector<std::string>& medicineIds);
    ~Conflict();

    std::string getDescription() const;
    ConflictSeverity getSeverity() const;
    const std::vector<std::string>& getMedicineIds() const;
    std::string getSeverityString() const;

private:
    std::string description;
    ConflictSeverity severity;
    std::vector<std::string> medicineIds;
};

class ConflictResult {
public:
    ConflictResult();
    ~ConflictResult();

    void addConflict(const Conflict& conflict);
    const std::vector<Conflict>& getConflicts() const;
    bool hasConflicts() const;
    bool hasCriticalConflicts() const;
    size_t getConflictCount() const;
    void clear();

private:
    std::vector<Conflict> conflicts;
};

} // namespace medicore
