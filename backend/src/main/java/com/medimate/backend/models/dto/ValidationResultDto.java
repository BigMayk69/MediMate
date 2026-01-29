package com.medimate.backend.models.dto;

import java.util.ArrayList;
import java.util.List;

public class ValidationResultDto {

    private boolean hasConflicts;

    private int conflictCount;

    private boolean hasCritical;

    private List<ConflictDto> conflicts = new ArrayList<>();

    public boolean isHasConflicts() {
        return hasConflicts;
    }

    public void setHasConflicts(boolean hasConflicts) {
        this.hasConflicts = hasConflicts;
    }

    public int getConflictCount() {
        return conflictCount;
    }

    public void setConflictCount(int conflictCount) {
        this.conflictCount = conflictCount;
    }

    public boolean isHasCritical() {
        return hasCritical;
    }

    public void setHasCritical(boolean hasCritical) {
        this.hasCritical = hasCritical;
    }

    public List<ConflictDto> getConflicts() {
        return conflicts;
    }

    public void setConflicts(List<ConflictDto> conflicts) {
        this.conflicts = conflicts;
    }
}
