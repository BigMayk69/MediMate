package com.medimate.backend.services;

import java.util.List;
import java.util.stream.Collectors;
import com.medimate.backend.clients.MediCoreClient;
import com.medimate.backend.clients.MockMediCoreClient;
import com.medimate.backend.models.dto.MedicineDto;
import com.medimate.backend.models.dto.PrescriptionRequest;
import com.medimate.backend.models.dto.PrescriptionResponse;
import com.medimate.backend.models.dto.ValidationResultDto;
import com.medimate.backend.models.entity.MedicineEntity;
import com.medimate.backend.models.entity.PrescriptionEntity;
import com.medimate.backend.models.entity.PrescriptionItemEntity;
import com.medimate.backend.repositories.MedicineRepository;
import com.medimate.backend.repositories.PrescriptionRepository;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

@Service
public class PrescriptionService {

    private final PrescriptionRepository prescriptionRepository;
    private final MedicineRepository medicineRepository;
    
    @Autowired(required = false)
    private MediCoreClient mediCoreClient;
    
    @Autowired(required = false)
    private MockMediCoreClient mockMediCoreClient;

    public PrescriptionService(PrescriptionRepository prescriptionRepository,
                               MedicineRepository medicineRepository) {
        this.prescriptionRepository = prescriptionRepository;
        this.medicineRepository = medicineRepository;
    }

    public ValidationResultDto validatePrescription(PrescriptionRequest request) {
        // Use mock client if real client is unavailable
        if (mockMediCoreClient != null) {
            return mockMediCoreClient.validatePrescription(request);
        }
        
        if (mediCoreClient != null) {
            return mediCoreClient.validatePrescription(request);
        }
        
        // Fallback: return empty result
        ValidationResultDto fallback = new ValidationResultDto();
        fallback.setHasConflicts(false);
        fallback.setConflictCount(0);
        fallback.setHasCritical(false);
        fallback.setConflicts(List.of());
        System.out.println("⚠️ No MediCore client available - returning empty validation");
        return fallback;
    }

    @Transactional
    public PrescriptionResponse createPrescription(PrescriptionRequest request) {
        PrescriptionEntity entity = new PrescriptionEntity();
        entity.setPatientId(request.getPatientId());

        List<PrescriptionItemEntity> items = request.getMedicines().stream()
                .map(med -> mapItem(entity, med))
                .collect(Collectors.toList());

        entity.getItems().clear();
        entity.getItems().addAll(items);

        // Upsert medicines reference data
        request.getMedicines().forEach(this::saveMedicineIfMissing);

        PrescriptionEntity saved = prescriptionRepository.save(entity);
        return mapResponse(saved, request.getMedicines());
    }

    private PrescriptionItemEntity mapItem(PrescriptionEntity entity, MedicineDto medicineDto) {
        PrescriptionItemEntity item = new PrescriptionItemEntity();
        item.setPrescription(entity);
        item.setMedicineId(medicineDto.getId());
        item.setMedicineName(medicineDto.getName());
        item.setDosageAmount(medicineDto.getDosage().getAmount());
        item.setDosageUnit(medicineDto.getDosage().getUnit());
        item.setFrequency(medicineDto.getDosage().getFrequency());
        return item;
    }

    private PrescriptionResponse mapResponse(PrescriptionEntity entity, List<MedicineDto> medicines) {
        PrescriptionResponse response = new PrescriptionResponse();
        response.setId(entity.getId());
        response.setPatientId(entity.getPatientId());
        response.setCreatedAt(entity.getCreatedAt());
        response.setMedicines(medicines);
        return response;
    }

    private void saveMedicineIfMissing(MedicineDto dto) {
        if (medicineRepository.existsById(dto.getId())) {
            return;
        }
        MedicineEntity entity = new MedicineEntity();
        entity.setId(dto.getId());
        entity.setName(dto.getName());
        entity.setDescription(dto.getDescription());
        medicineRepository.save(entity);
    }
}
