#include <cassert>
#include <iostream>
#include "medicore/conflict.hpp"

void testConflictCreation() {
    medicore::Conflict conflict("Test conflict", medicore::ConflictSeverity::HIGH);
    assert(conflict.getDescription() == "Test conflict");
    assert(conflict.getSeverity() == medicore::ConflictSeverity::HIGH);
    assert(conflict.getSeverityString() == "HIGH");
    std::cout << "✓ Conflict creation test passed" << std::endl;
}

void testConflictWithMedicines() {
    std::vector<std::string> medIds = {"MED001", "MED002"};
    medicore::Conflict conflict("Drug interaction", medicore::ConflictSeverity::CRITICAL, medIds);
    
    assert(conflict.getMedicineIds().size() == 2);
    assert(conflict.getMedicineIds()[0] == "MED001");
    assert(conflict.getSeverity() == medicore::ConflictSeverity::CRITICAL);
    std::cout << "✓ Conflict with medicines test passed" << std::endl;
}

void testConflictSeverityLevels() {
    medicore::Conflict none("None", medicore::ConflictSeverity::NONE);
    medicore::Conflict low("Low", medicore::ConflictSeverity::LOW);
    medicore::Conflict medium("Medium", medicore::ConflictSeverity::MEDIUM);
    medicore::Conflict high("High", medicore::ConflictSeverity::HIGH);
    medicore::Conflict critical("Critical", medicore::ConflictSeverity::CRITICAL);
    
    assert(none.getSeverityString() == "NONE");
    assert(low.getSeverityString() == "LOW");
    assert(medium.getSeverityString() == "MEDIUM");
    assert(high.getSeverityString() == "HIGH");
    assert(critical.getSeverityString() == "CRITICAL");
    std::cout << "✓ Conflict severity levels test passed" << std::endl;
}

void testConflictResult() {
    medicore::ConflictResult result;
    assert(result.hasConflicts() == false);
    assert(result.hasCriticalConflicts() == false);
    assert(result.getConflictCount() == 0);
    
    medicore::Conflict conflict("Test", medicore::ConflictSeverity::LOW);
    result.addConflict(conflict);
    assert(result.hasConflicts() == true);
    assert(result.getConflicts().size() == 1);
    assert(result.getConflictCount() == 1);
    
    std::cout << "✓ Conflict result test passed" << std::endl;
}

void testCriticalConflictDetection() {
    medicore::ConflictResult result;
    
    // Add low severity conflict
    medicore::Conflict low("Low severity", medicore::ConflictSeverity::LOW);
    result.addConflict(low);
    assert(result.hasCriticalConflicts() == false);
    
    // Add high severity conflict
    medicore::Conflict high("High severity", medicore::ConflictSeverity::HIGH);
    result.addConflict(high);
    assert(result.hasCriticalConflicts() == true);
    
    std::cout << "✓ Critical conflict detection test passed" << std::endl;
}

void testConflictResultClear() {
    medicore::ConflictResult result;
    
    result.addConflict(medicore::Conflict("Test1", medicore::ConflictSeverity::LOW));
    result.addConflict(medicore::Conflict("Test2", medicore::ConflictSeverity::MEDIUM));
    assert(result.getConflictCount() == 2);
    
    result.clear();
    assert(result.getConflictCount() == 0);
    assert(result.hasConflicts() == false);
    
    std::cout << "✓ Conflict result clear test passed" << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "  Running MediCore Conflict Tests..." << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    try {
        testConflictCreation();
        testConflictWithMedicines();
        testConflictSeverityLevels();
        testConflictResult();
        testCriticalConflictDetection();
        testConflictResultClear();
        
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
