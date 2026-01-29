package com.medimate.backend.controllers;

import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.when;
import static org.springframework.test.web.servlet.request.MockMvcRequestBuilders.post;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.jsonPath;
import static org.springframework.test.web.servlet.result.MockMvcResultMatchers.status;

import com.fasterxml.jackson.databind.ObjectMapper;
import com.medimate.backend.models.dto.DosageDto;
import com.medimate.backend.models.dto.MedicineDto;
import com.medimate.backend.models.dto.PrescriptionRequest;
import com.medimate.backend.models.dto.ValidationResultDto;
import com.medimate.backend.services.PrescriptionService;
import java.util.List;
import org.junit.jupiter.api.Test;
import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.boot.test.autoconfigure.web.servlet.WebMvcTest;
import org.springframework.boot.test.mock.mockito.MockBean;
import org.springframework.http.MediaType;
import org.springframework.test.web.servlet.MockMvc;

@WebMvcTest(PrescriptionController.class)
class PrescriptionControllerTest {

    @Autowired
    private MockMvc mockMvc;

    @Autowired
    private ObjectMapper objectMapper;

    @MockBean
    private PrescriptionService prescriptionService;

    @Test
    void validate_returns_result_from_service() throws Exception {
        PrescriptionRequest request = sampleRequest();
        ValidationResultDto result = new ValidationResultDto();
        result.setHasConflicts(false);
        result.setConflictCount(0);
        when(prescriptionService.validatePrescription(any())).thenReturn(result);

        mockMvc.perform(post("/api/prescription/validate")
                        .contentType(MediaType.APPLICATION_JSON)
                        .content(objectMapper.writeValueAsString(request)))
                .andExpect(status().isOk())
                .andExpect(jsonPath("$.hasConflicts").value(false))
                .andExpect(jsonPath("$.conflictCount").value(0));
    }

    private PrescriptionRequest sampleRequest() {
        DosageDto dosage = new DosageDto();
        dosage.setAmount(50);
        dosage.setUnit("mg");
        dosage.setFrequency(1);

        MedicineDto medicine = new MedicineDto();
        medicine.setId("MED123");
        medicine.setName("Sample");
        medicine.setDosage(dosage);

        PrescriptionRequest request = new PrescriptionRequest();
        request.setPatientId("P-123");
        request.setMedicines(List.of(medicine));
        return request;
    }
}
