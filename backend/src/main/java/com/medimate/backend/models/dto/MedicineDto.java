package com.medimate.backend.models.dto;

import jakarta.validation.Valid;
import jakarta.validation.constraints.NotBlank;
import jakarta.validation.constraints.NotNull;

public class MedicineDto {

    @NotBlank
    private String id;

    @NotBlank
    private String name;

    private String description;

    @Valid
    @NotNull
    private DosageDto dosage;

    public String getId() {
        return id;
    }

    public void setId(String id) {
        this.id = id;
    }

    public String getName() {
        return name;
    }

    public void setName(String name) {
        this.name = name;
    }

    public String getDescription() {
        return description;
    }

    public void setDescription(String description) {
        this.description = description;
    }

    public DosageDto getDosage() {
        return dosage;
    }

    public void setDosage(DosageDto dosage) {
        this.dosage = dosage;
    }
}
