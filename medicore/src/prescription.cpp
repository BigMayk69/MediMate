#include "medicore/prescription.hpp"
#include <algorithm>

namespace medicore {

Prescription::Prescription() = default;

Prescription::~Prescription() = default;

void Prescription::addMedicine(const Medicine& medicine) {
    medicines.push_back(medicine);
}

const std::vector<Medicine>& Prescription::getMedicines() const {
    return medicines;
}

void Prescription::setPatientId(const std::string& id) {
    patientId = id;
}

std::string Prescription::getPatientId() const {
    return patientId;
}

size_t Prescription::getMedicineCount() const {
    return medicines.size();
}

bool Prescription::hasMedicine(const std::string& medicineId) const {
    return std::find_if(medicines.begin(), medicines.end(),
                       [&medicineId](const Medicine& m) {
                           return m.getId() == medicineId;
                       }) != medicines.end();
}

void Prescription::removeMedicine(const std::string& medicineId) {
    medicines.erase(
        std::remove_if(medicines.begin(), medicines.end(),
                      [&medicineId](const Medicine& m) {
                          return m.getId() == medicineId;
                      }),
        medicines.end());
}

void Prescription::clear() {
    medicines.clear();
}

} // namespace medicore
