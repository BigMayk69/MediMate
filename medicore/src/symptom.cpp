#include "medicore/symptom.hpp"
#include <stdexcept>
#include <algorithm>

namespace medicore {

Symptom::Symptom(const std::string& name, int severity)
    : name(name), severity(severity) {
    if (severity < 1 || severity > 10) {
        throw std::invalid_argument("Severity must be between 1 and 10");
    }
}

Symptom::~Symptom() = default;

std::string Symptom::getName() const {
    return name;
}

int Symptom::getSeverity() const {
    return severity;
}

void Symptom::setSeverity(int severity) {
    if (severity < 1 || severity > 10) {
        throw std::invalid_argument("Severity must be between 1 and 10");
    }
    this->severity = severity;
}

bool Symptom::isSevere() const {
    return severity >= 7;
}

} // namespace medicore
