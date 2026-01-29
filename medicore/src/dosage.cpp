#include "medicore/dosage.hpp"
#include <stdexcept>

namespace medicore {

Dosage::Dosage() : amount(0.0), unit("mg"), frequency(1) {}

Dosage::Dosage(double amount, const std::string& unit, int frequency)
    : amount(amount), unit(unit), frequency(frequency) {
    if (amount < 0) {
        throw std::invalid_argument("Dosage amount cannot be negative");
    }
    if (frequency < 1) {
        throw std::invalid_argument("Frequency must be at least 1");
    }
}

Dosage::~Dosage() = default;

double Dosage::getAmount() const {
    return amount;
}

std::string Dosage::getUnit() const {
    return unit;
}

int Dosage::getFrequency() const {
    return frequency;
}

double Dosage::getDailyAmount() const {
    return amount * frequency;
}

} // namespace medicore
