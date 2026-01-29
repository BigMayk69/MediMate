#pragma once

#include <string>

namespace medicore {

class Dosage {
public:
    Dosage();
    Dosage(double amount, const std::string& unit, int frequency);
    ~Dosage();

    double getAmount() const;
    std::string getUnit() const;
    int getFrequency() const;
    double getDailyAmount() const; // Total daily dosage

private:
    double amount;
    std::string unit;
    int frequency; // times per day
};

} // namespace medicore
