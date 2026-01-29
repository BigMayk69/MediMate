package com.medimate.backend.config;

import com.medimate.backend.models.entity.MedicineEntity;
import com.medimate.backend.repositories.MedicineRepository;
import org.springframework.boot.CommandLineRunner;
import org.springframework.context.annotation.Bean;
import org.springframework.context.annotation.Configuration;

@Configuration
public class DataSeeder {

    @Bean
    CommandLineRunner initDatabase(MedicineRepository medicineRepository) {
        return args -> {
            // Only seed if database is empty
            if (medicineRepository.count() == 0) {
                // Common medicines
                medicineRepository.save(createMedicine("ASPIRIN", "Aspirin"));
                medicineRepository.save(createMedicine("WARFARIN", "Warfarin"));
                medicineRepository.save(createMedicine("PARACETAMOL", "Paracetamol"));
                medicineRepository.save(createMedicine("IBUPROFEN", "Ibuprofen"));
                medicineRepository.save(createMedicine("AMOXICILLIN", "Amoxicillin"));
                medicineRepository.save(createMedicine("METFORMIN", "Metformin"));
                medicineRepository.save(createMedicine("LISINOPRIL", "Lisinopril"));
                medicineRepository.save(createMedicine("ATORVASTATIN", "Atorvastatin"));
                medicineRepository.save(createMedicine("OMEPRAZOLE", "Omeprazole"));
                medicineRepository.save(createMedicine("LEVOTHYROXINE", "Levothyroxine"));
                medicineRepository.save(createMedicine("AZITHROMYCIN", "Azithromycin"));
                medicineRepository.save(createMedicine("METOPROLOL", "Metoprolol"));
                medicineRepository.save(createMedicine("AMLODIPINE", "Amlodipine"));
                medicineRepository.save(createMedicine("SIMVASTATIN", "Simvastatin"));
                medicineRepository.save(createMedicine("LOSARTAN", "Losartan"));
                medicineRepository.save(createMedicine("GABAPENTIN", "Gabapentin"));
                medicineRepository.save(createMedicine("HYDROCHLOROTHIAZIDE", "Hydrochlorothiazide"));
                medicineRepository.save(createMedicine("CETIRIZINE", "Cetirizine"));
                medicineRepository.save(createMedicine("PREDNISONE", "Prednisone"));
                medicineRepository.save(createMedicine("TRAMADOL", "Tramadol"));

                System.out.println("Database seeded with " + medicineRepository.count() + " medicines");
            }
        };
    }

    private MedicineEntity createMedicine(String id, String name) {
        MedicineEntity medicine = new MedicineEntity();
        medicine.setId(id);
        medicine.setName(name);
        return medicine;
    }
}
