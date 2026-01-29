package com.medimate.backend.services;

import com.medimate.backend.models.dto.MedicineDto;
import com.medimate.backend.models.entity.MedicineEntity;
import com.medimate.backend.repositories.MedicineRepository;
import org.springframework.stereotype.Service;
import org.springframework.transaction.annotation.Transactional;

import java.util.List;
import java.util.stream.Collectors;

@Service
public class MedicineService {

    private final MedicineRepository medicineRepository;

    public MedicineService(MedicineRepository medicineRepository) {
        this.medicineRepository = medicineRepository;
    }

    public List<MedicineDto> getAllMedicines() {
        return medicineRepository.findAll().stream()
                .map(this::toDto)
                .collect(Collectors.toList());
    }

    public MedicineDto getMedicineById(String id) {
        MedicineEntity medicine = medicineRepository.findById(id)
                .orElseThrow(() -> new IllegalArgumentException("Medicine not found with id: " + id));
        return toDto(medicine);
    }

    public List<MedicineDto> searchMedicines(String query) {
        String searchQuery = query.toLowerCase();
        return medicineRepository.findAll().stream()
                .filter(med -> med.getName().toLowerCase().contains(searchQuery) ||
                              med.getId().toLowerCase().contains(searchQuery))
                .map(this::toDto)
                .collect(Collectors.toList());
    }

    @Transactional
    public MedicineDto createMedicine(MedicineDto dto) {
        // Check if medicine with same ID already exists
        if (medicineRepository.existsById(dto.getId())) {
            throw new IllegalArgumentException("Medicine with id " + dto.getId() + " already exists");
        }

        MedicineEntity entity = new MedicineEntity();
        entity.setId(dto.getId());
        entity.setName(dto.getName());
        
        MedicineEntity saved = medicineRepository.save(entity);
        return toDto(saved);
    }

    @Transactional
    public MedicineDto updateMedicine(String id, MedicineDto dto) {
        MedicineEntity entity = medicineRepository.findById(id)
                .orElseThrow(() -> new IllegalArgumentException("Medicine not found with id: " + id));
        
        entity.setName(dto.getName());
        
        MedicineEntity updated = medicineRepository.save(entity);
        return toDto(updated);
    }

    @Transactional
    public void deleteMedicine(String id) {
        if (!medicineRepository.existsById(id)) {
            throw new IllegalArgumentException("Medicine not found with id: " + id);
        }
        medicineRepository.deleteById(id);
    }

    private MedicineDto toDto(MedicineEntity entity) {
        MedicineDto dto = new MedicineDto();
        dto.setId(entity.getId());
        dto.setName(entity.getName());
        return dto;
    }
}
