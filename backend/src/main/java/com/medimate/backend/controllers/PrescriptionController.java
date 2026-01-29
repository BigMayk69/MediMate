package com.medimate.backend.controllers;

import com.medimate.backend.models.dto.PrescriptionRequest;
import com.medimate.backend.models.dto.PrescriptionResponse;
import com.medimate.backend.models.dto.ValidationResultDto;
import com.medimate.backend.services.PrescriptionService;
import jakarta.validation.Valid;
import org.springframework.http.HttpStatus;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.ResponseStatus;
import org.springframework.web.bind.annotation.RestController;

@RestController
@RequestMapping("/api/prescription")
public class PrescriptionController {

    private final PrescriptionService prescriptionService;

    public PrescriptionController(PrescriptionService prescriptionService) {
        this.prescriptionService = prescriptionService;
    }

    @PostMapping("/validate")
    public ValidationResultDto validate(@Valid @RequestBody PrescriptionRequest request) {
        return prescriptionService.validatePrescription(request);
    }

    @PostMapping
    @ResponseStatus(HttpStatus.CREATED)
    public PrescriptionResponse create(@Valid @RequestBody PrescriptionRequest request) {
        return prescriptionService.createPrescription(request);
    }
}
