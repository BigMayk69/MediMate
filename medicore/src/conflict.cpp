#include "medicore/conflict.hpp"

namespace medicore {

Conflict::Conflict(const std::string& description, ConflictSeverity severity)
    : description(description), severity(severity) {}

Conflict::Conflict(const std::string& description, ConflictSeverity severity,
                   const std::vector<std::string>& medicineIds)
    : description(description), severity(severity), medicineIds(medicineIds) {}

Conflict::~Conflict() = default;

std::string Conflict::getDescription() const {
    return description;
}

ConflictSeverity Conflict::getSeverity() const {
    return severity;
}

const std::vector<std::string>& Conflict::getMedicineIds() const {
    return medicineIds;
}

std::string Conflict::getSeverityString() const {
    switch (severity) {
        case ConflictSeverity::NONE: return "NONE";
        case ConflictSeverity::LOW: return "LOW";
        case ConflictSeverity::MEDIUM: return "MEDIUM";
        case ConflictSeverity::HIGH: return "HIGH";
        case ConflictSeverity::CRITICAL: return "CRITICAL";
        default: return "UNKNOWN";
    }
}

ConflictResult::ConflictResult() = default;

ConflictResult::~ConflictResult() = default;

void ConflictResult::addConflict(const Conflict& conflict) {
    conflicts.push_back(conflict);
}

const std::vector<Conflict>& ConflictResult::getConflicts() const {
    return conflicts;
}

bool ConflictResult::hasConflicts() const {
    return !conflicts.empty();
}

bool ConflictResult::hasCriticalConflicts() const {
    for (const auto& conflict : conflicts) {
        if (conflict.getSeverity() == ConflictSeverity::CRITICAL ||
            conflict.getSeverity() == ConflictSeverity::HIGH) {
            return true;
        }
    }
    return false;
}

size_t ConflictResult::getConflictCount() const {
    return conflicts.size();
}

void ConflictResult::clear() {
    conflicts.clear();
}

} // namespace medicore
