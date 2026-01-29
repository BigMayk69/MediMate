#pragma once

#include <string>
#include "dosage.hpp"

namespace medicore {

class Medicine {
public:
    Medicine(const std::string& name, const std::string& id);
    ~Medicine();

    std::string getName() const;
    std::string getId() const;
    void setDosage(const Dosage& dosage);
    Dosage getDosage() const;
    std::string getNormalizedName() const; // Lowercase name for comparison
    
    bool operator==(const Medicine& other) const;

private:
    std::string name;
    std::string id;
    Dosage dosage;
};

} // namespace medicore
