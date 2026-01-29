#pragma once

#include <string>
#include <vector>
#include "medicine.hpp"

namespace medicore {

class Prescription {
public:
    Prescription();
    ~Prescription();

    void addMedicine(const Medicine& medicine);
    const std::vector<Medicine>& getMedicines() const;
    void setPatientId(const std::string& id);
    std::string getPatientId() const;
    
    size_t getMedicineCount() const;
    bool hasMedicine(const std::string& medicineId) const;
    void removeMedicine(const std::string& medicineId);
    void clear();

private:
    std::string patientId;
    std::vector<Medicine> medicines;
};

} // namespace medicore
