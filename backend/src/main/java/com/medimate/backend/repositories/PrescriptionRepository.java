package com.medimate.backend.repositories;

import com.medimate.backend.models.entity.PrescriptionEntity;
import org.springframework.data.jpa.repository.JpaRepository;

public interface PrescriptionRepository extends JpaRepository<PrescriptionEntity, String> {
}
