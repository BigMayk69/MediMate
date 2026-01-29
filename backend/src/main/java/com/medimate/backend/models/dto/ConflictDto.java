package com.medimate.backend.models.dto;

import java.util.ArrayList;
import java.util.List;

public class ConflictDto {

    private String severity;

    private String description;

    private List<String> medicines = new ArrayList<>();

    public String getSeverity() {
        return severity;
    }

    public void setSeverity(String severity) {
        this.severity = severity;
    }

    public String getDescription() {
        return description;
    }

    public void setDescription(String description) {
        this.description = description;
    }

    public List<String> getMedicines() {
        return medicines;
    }

    public void setMedicines(List<String> medicines) {
        this.medicines = medicines;
    }
}
