package com.medimate.backend.clients;

import com.medimate.backend.models.dto.ConflictDto;
import com.medimate.backend.models.dto.ValidationResultDto;
import com.medimate.backend.models.dto.PrescriptionRequest;
import org.springframework.boot.autoconfigure.condition.ConditionalOnProperty;
import org.springframework.stereotype.Component;

import java.util.ArrayList;
import java.util.List;
import java.util.Random;

@Component
@ConditionalOnProperty(name = "medicore.engine.enabled", havingValue = "false", matchIfMissing = false)
public class MockMediCoreClient {
    
    private static final Random random = new Random();
    
    // Known drug interactions for simulation
    private static final String[][] KNOWN_CONFLICTS = {
        {"WARFARIN", "ASPIRIN", "HIGH", "Increased bleeding risk - both are anticoagulants"},
        {"WARFARIN", "IBUPROFEN", "HIGH", "Increased bleeding risk - NSAID interaction"},
        {"ASPIRIN", "IBUPROFEN", "MEDIUM", "Increased gastrointestinal bleeding risk"},
        {"METFORMIN", "ATORVASTATIN", "LOW", "Monitor for muscle pain - statin interaction"},
        {"LISINOPRIL", "LOSARTAN", "HIGH", "Duplicate therapy - both are ACE/ARB inhibitors"},
        {"OMEPRAZOLE", "LEVOTHYROXINE", "MEDIUM", "Reduced absorption - take at different times"},
        {"PREDNISONE", "IBUPROFEN", "MEDIUM", "Increased gastrointestinal bleeding risk"},
        {"AMOXICILLIN", "METFORMIN", "LOW", "May affect blood sugar levels"},
        {"AZITHROMYCIN", "WARFARIN", "MEDIUM", "May increase anticoagulant effect"}
    };
    
    public ValidationResultDto validatePrescription(PrescriptionRequest request) {
        System.out.println("🔧 Using MOCK MediCore validation (standalone mode)");
        
        List<ConflictDto> conflicts = new ArrayList<>();
        
        // Simulate conflict detection
        for (int i = 0; i < request.getMedicines().size(); i++) {
            for (int j = i + 1; j < request.getMedicines().size(); j++) {
                String med1 = request.getMedicines().get(i).getId();
                String med2 = request.getMedicines().get(j).getId();
                
                // Check for known conflicts
                for (String[] conflict : KNOWN_CONFLICTS) {
                    if ((conflict[0].equals(med1) && conflict[1].equals(med2)) ||
                        (conflict[0].equals(med2) && conflict[1].equals(med1))) {
                        
                        ConflictDto conflictDto = new ConflictDto();
                        conflictDto.setSeverity(conflict[2]);
                        conflictDto.setDescription(conflict[3]);
                        List<String> meds = new ArrayList<>();
                        meds.add(conflict[0]);
                        meds.add(conflict[1]);
                        conflictDto.setMedicines(meds);
                        conflicts.add(conflictDto);
                    }
                }
            }
        }
        
        ValidationResultDto result = new ValidationResultDto();
        result.setHasConflicts(!conflicts.isEmpty());
        result.setConflictCount(conflicts.size());
        result.setHasCritical(conflicts.stream().anyMatch(c -> "HIGH".equals(c.getSeverity())));
        result.setConflicts(conflicts);
        
        System.out.println("📋 Mock validation complete: " + conflicts.size() + " conflicts found");
        
        return result;
    }
}
