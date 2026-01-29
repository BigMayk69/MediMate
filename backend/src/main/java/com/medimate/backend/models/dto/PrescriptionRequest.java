package com.medimate.backend.models.dto;

import java.util.List;
import jakarta.validation.Valid;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotEmpty;
import jakarta.validation.constraints.Size;

public class PrescriptionRequest {

    @NotBlank
    private String patientId;

    @Valid
    @NotEmpty
    @Size(min = 1, message = "At least one medicine is required")
    private List<MedicineDto> medicines;

    public String getPatientId() {
        return patientId;
    }

    public void setPatientId(String patientId) {
        this.patientId = patientId;
    }

    public List<MedicineDto> getMedicines() {
        return medicines;
    }

    public void setMedicines(List<MedicineDto> medicines) {
        this.medicines = medicines;
    }
}
