#include "medicore/medicine.hpp"
#include <algorithm>
#include <cctype>

namespace medicore {

Medicine::Medicine(const std::string& name, const std::string& id)
    : name(name), id(id) {}

Medicine::~Medicine() = default;

std::string Medicine::getName() const {
    return name;
}

std::string Medicine::getId() const {
    return id;
}

void Medicine::setDosage(const Dosage& dosage) {
    this->dosage = dosage;
}

Dosage Medicine::getDosage() const {
    return dosage;
}

std::string Medicine::getNormalizedName() const {
    std::string normalized = name;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return normalized;
}

bool Medicine::operator==(const Medicine& other) const {
    return id == other.id;
}

} // namespace medicore
