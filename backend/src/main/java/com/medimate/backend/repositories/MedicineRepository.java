package com.medimate.backend.repositories;

import com.medimate.backend.models.entity.MedicineEntity;
import org.springframework.data.jpa.repository.JpaRepository;

public interface MedicineRepository extends JpaRepository<MedicineEntity, String> {
}
