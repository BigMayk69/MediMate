package com.medimate.backend.services;

import static org.junit.jupiter.api.Assertions.assertEquals;
import static org.mockito.ArgumentMatchers.any;
import static org.mockito.Mockito.times;
import static org.mockito.Mockito.verify;
import static org.mockito.Mockito.when;

import java.time.Instant;
import java.util.List;
import com.medimate.backend.clients.MediCoreClient;
import com.medimate.backend.models.dto.DosageDto;
import com.medimate.backend.models.dto.MedicineDto;
import com.medimate.backend.models.dto.PrescriptionRequest;
import com.medimate.backend.models.dto.PrescriptionResponse;
import com.medimate.backend.models.dto.ValidationResultDto;
import com.medimate.backend.models.entity.PrescriptionEntity;
import com.medimate.backend.repositories.MedicineRepository;
import com.medimate.backend.repositories.PrescriptionRepository;
import org.junit.jupiter.api.Test;
import org.junit.jupiter.api.extension.ExtendWith;
import org.mockito.InjectMocks;
import org.mockito.Mock;
import org.mockito.junit.jupiter.MockitoExtension;
import org.springframework.test.util.ReflectionTestUtils;

@ExtendWith(MockitoExtension.class)
class PrescriptionServiceTest {

    @Mock
    private PrescriptionRepository prescriptionRepository;

    @Mock
    private MedicineRepository medicineRepository;

    @Mock
    private MediCoreClient mediCoreClient;

    @InjectMocks
    private PrescriptionService prescriptionService;

    @Test
    void createPrescription_persists_and_maps_response() {
        PrescriptionRequest request = sampleRequest();

        PrescriptionEntity saved = new PrescriptionEntity();
        saved.setId("RX-1");
        saved.setPatientId("P001");
        saved.setCreatedAt(Instant.parse("2024-01-01T00:00:00Z"));

        when(medicineRepository.existsById("MED001")).thenReturn(false);
        when(prescriptionRepository.save(any(PrescriptionEntity.class))).thenReturn(saved);

        PrescriptionResponse response = prescriptionService.createPrescription(request);

        assertEquals("RX-1", response.getId());
        assertEquals("P001", response.getPatientId());
        assertEquals(1, response.getMedicines().size());
        verify(medicineRepository, times(1)).save(any());
        verify(prescriptionRepository, times(1)).save(any());
    }

    @Test
    void validatePrescription_delegates_to_client() {
        PrescriptionRequest request = sampleRequest();
        ValidationResultDto validation = new ValidationResultDto();
        validation.setHasConflicts(false);
        ReflectionTestUtils.setField(prescriptionService, "mediCoreClient", mediCoreClient);
        when(mediCoreClient.validatePrescription(request)).thenReturn(validation);

        ValidationResultDto result = prescriptionService.validatePrescription(request);
        assertEquals(false, result.isHasConflicts());
        verify(mediCoreClient, times(1)).validatePrescription(request);
    }

    private PrescriptionRequest sampleRequest() {
        DosageDto dosage = new DosageDto();
        dosage.setAmount(100);
        dosage.setUnit("mg");
        dosage.setFrequency(2);

        MedicineDto medicine = new MedicineDto();
        medicine.setId("MED001");
        medicine.setName("Aspirin");
        medicine.setDosage(dosage);

        PrescriptionRequest request = new PrescriptionRequest();
        request.setPatientId("P001");
        request.setMedicines(List.of(medicine));
        return request;
    }
}
