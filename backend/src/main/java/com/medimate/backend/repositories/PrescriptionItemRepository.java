package com.medimate.backend.repositories;

import com.medimate.backend.models.entity.PrescriptionItemEntity;
import org.springframework.data.jpa.repository.JpaRepository;

public interface PrescriptionItemRepository extends JpaRepository<PrescriptionItemEntity, String> {
}
