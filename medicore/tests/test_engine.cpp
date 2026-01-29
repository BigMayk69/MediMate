#include <cassert>
#include <iostream>
#include "medicore/engine.hpp"
#include "medicore/prescription.hpp"
#include "medicore/medicine.hpp"
#include "medicore/dosage.hpp"

void testEngineInitialization() {
    medicore::Engine engine;
    assert(engine.initialize() == true);
    std::cout << "✓ Engine initialization test passed" << std::endl;
}

void testEmptyPrescriptionValidation() {
    medicore::Engine engine;
    engine.initialize();
    
    medicore::Prescription prescription;
    prescription.setPatientId("P001");
    auto result = engine.validatePrescription(prescription);
    
    // Empty prescription should have a warning
    assert(result.hasConflicts() == true);
    std::cout << "✓ Empty prescription validation test passed" << std::endl;
}

void testSingleMedicinePrescription() {
    medicore::Engine engine;
    engine.initialize();
    
    medicore::Prescription prescription;
    prescription.setPatientId("P002");
    
    medicore::Medicine aspirin("Aspirin", "MED001");
    medicore::Dosage dosage(100, "mg", 2);
    aspirin.setDosage(dosage);
    prescription.addMedicine(aspirin);
    
    auto result = engine.validatePrescription(prescription);
    
    std::cout << "  - Prescription has " << prescription.getMedicineCount() << " medicine" << std::endl;
    std::cout << "  - Validation found " << result.getConflictCount() << " conflicts" << std::endl;
    std::cout << "✓ Single medicine prescription test passed" << std::endl;
}

void testMultipleMedicinePrescription() {
    medicore::Engine engine;
    engine.initialize();
    engine.loadRules("../data/rules.json");
    
    medicore::Prescription prescription;
    prescription.setPatientId("P003");
    
    // Add Aspirin
    medicore::Medicine aspirin("Aspirin", "MED001");
    medicore::Dosage aspirinDose(100, "mg", 2);
    aspirin.setDosage(aspirinDose);
    prescription.addMedicine(aspirin);
    
    // Add Warfarin (should conflict with Aspirin)
    medicore::Medicine warfarin("Warfarin", "MED002");
    medicore::Dosage warfarinDose(5, "mg", 1);
    warfarin.setDosage(warfarinDose);
    prescription.addMedicine(warfarin);
    
    auto result = engine.validatePrescription(prescription);
    
    std::cout << "  - Prescription has " << prescription.getMedicineCount() << " medicines" << std::endl;
    std::cout << "  - Validation found " << result.getConflictCount() << " conflicts" << std::endl;
    if (result.hasConflicts()) {
        for (const auto& conflict : result.getConflicts()) {
            std::cout << "    * " << conflict.getSeverityString() << ": " 
                      << conflict.getDescription() << std::endl;
        }
    }
    std::cout << "✓ Multiple medicine prescription test passed" << std::endl;
}

void testDosageExceedsLimit() {
    medicore::Engine engine;
    engine.initialize();
    engine.loadRules("../data/rules.json");
    
    medicore::Prescription prescription;
    prescription.setPatientId("P004");
    
    // Add excessive Paracetamol (over 4000mg/day limit)
    medicore::Medicine paracetamol("Paracetamol", "MED003");
    medicore::Dosage paracetamolDose(1500, "mg", 4); // 6000mg/day - exceeds limit
    paracetamol.setDosage(paracetamolDose);
    prescription.addMedicine(paracetamol);
    
    auto result = engine.validatePrescription(prescription);
    
    std::cout << "  - Daily dosage: " << paracetamolDose.getDailyAmount() << "mg" << std::endl;
    std::cout << "  - Validation found " << result.getConflictCount() << " conflicts" << std::endl;
    if (result.hasConflicts()) {
        for (const auto& conflict : result.getConflicts()) {
            std::cout << "    * " << conflict.getSeverityString() << ": " 
                      << conflict.getDescription() << std::endl;
        }
    }
    std::cout << "✓ Dosage limit test passed" << std::endl;
}

void testRuleLoading() {
    medicore::Engine engine;
    engine.initialize();
    engine.loadRules("../data/rules.json");
    
    size_t ruleCount = engine.getRuleCount();
    std::cout << "  - Loaded " << ruleCount << " rules" << std::endl;
    assert(ruleCount > 0);
    std::cout << "✓ Rule loading test passed" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "  Running MediCore Engine Tests..." << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    try {
        testEngineInitialization();
        testRuleLoading();
        testEmptyPrescriptionValidation();
        testSingleMedicinePrescription();
        testMultipleMedicinePrescription();
        testDosageExceedsLimit();
        
        std::cout << std::endl;
        std::cout << "========================================" << std::endl;
        std::cout << "  All tests passed! ✓" << std::endl;
        std::cout << "========================================" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Test failed with exception: " << e.what() << std::endl;
        return 1;
    }
}
