package com.medimate.backend.clients;

import com.medimate.backend.config.MedicoreProperties;
import com.medimate.backend.models.dto.PrescriptionRequest;
import com.medimate.backend.models.dto.ValidationResultDto;
import org.springframework.boot.autoconfigure.condition.ConditionalOnProperty;
import org.springframework.http.ResponseEntity;
import org.springframework.stereotype.Component;
import org.springframework.web.client.RestClientException;
import org.springframework.web.client.RestTemplate;

@Component
@ConditionalOnProperty(name = "medicore.engine.enabled", havingValue = "true")
public class MediCoreClient {

    private final RestTemplate restTemplate;
    private final MedicoreProperties properties;

    public MediCoreClient(RestTemplate restTemplate, MedicoreProperties properties) {
        this.restTemplate = restTemplate;
        this.properties = properties;
    }

    public ValidationResultDto validatePrescription(PrescriptionRequest request) {
        String endpoint = properties.getUrl() + "/api/prescription/validate";
        try {
            ResponseEntity<ValidationResultDto> response = restTemplate.postForEntity(endpoint, request, ValidationResultDto.class);
            if (response.getBody() != null) {
                return response.getBody();
            }
            ValidationResultDto fallback = new ValidationResultDto();
            fallback.setHasConflicts(false);
            fallback.setConflictCount(0);
            fallback.setHasCritical(false);
            return fallback;
        } catch (RestClientException ex) {
            throw new IllegalStateException("Unable to reach MediCore engine", ex);
        }
    }
}
