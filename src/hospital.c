#include <stdio.h>
#include <string.h>
#include "hospital.h"

static int patientCount = 0;

int getRegisteredPatientCount(void) {
    return patientCount;
}

static void readLine(char *buffer, size_t size) {
    if (fgets(buffer, (int)size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

void initDoctors(Doctor doctors[], int count) {
    if (count >= 3) {
        doctors[0] = (Doctor){101, "Dr. Ananya Rao", "General Medicine", 500.0f};
        doctors[1] = (Doctor){102, "Dr. Karthik Subramanian", "Cardiology", 900.0f};
        doctors[2] = (Doctor){103, "Dr. Meera Nair", "Orthopedics", 750.0f};
    }
}

int registerPatient(Patient patients[], int maxCount) {
    if (patientCount >= maxCount) {
        printf("Patient limit reached.\n");
        return -1;
    }

    Patient *p = &patients[patientCount];
    p->id = 1001 + patientCount;
    p->doctorId = 0;
    p->roomNumber = 0;
    strcpy(p->treatmentNotes, "Pending evaluation");

    printf("Enter patient name: ");
    readLine(p->name, sizeof(p->name));

    printf("Enter age: ");
    scanf("%d", &p->age);
    getchar();

    printf("Contact type (1 = Mobile, 2 = Emergency Landline): ");
    scanf("%d", &p->contactType);
    getchar();

    if (p->contactType == 1) {
        printf("Enter mobile number: ");
        readLine(p->contact.mobile, sizeof(p->contact.mobile));
    } else {
        p->contactType = 2;
        printf("Enter emergency landline: ");
        readLine(p->contact.emergencyLandline, sizeof(p->contact.emergencyLandline));
    }

    FILE *fp = fopen("data/patients.txt", "a");
    if (fp != NULL) {
        const char *contactValue = (p->contactType == 1)
            ? p->contact.mobile
            : p->contact.emergencyLandline;
        fprintf(fp, "ID:%d | Name:%s | Age:%d | ContactType:%d | Contact:%s\n",
                p->id, p->name, p->age, p->contactType, contactValue);
        fclose(fp);
    }

    patientCount++;
    printf("Registered patient with ID %d (Total patients: %d).\n", p->id, patientCount);
    return p->id;
}

Patient *findPatientById(Patient patients[], int count, int targetId) {
    register int i;
    for (i = 0; i < count; i++) {
        if (patients[i].id == targetId) {
            return &patients[i];
        }
    }
    return NULL;
}

void assignDoctor(Patient *patient, const Doctor doctors[], int doctorCount) {
    if (patient == NULL) {
        printf("Patient not found.\n");
        return;
    }

    printf("\nAvailable Doctors:\n");
    for (int i = 0; i < doctorCount; i++) {
        printf("%d - %s (%s) [Fee: %.2f]\n",
               doctors[i].id, doctors[i].name,
               doctors[i].specialty, doctors[i].consultationFee);
    }

    int chosenId = 0;
    printf("Enter Doctor ID: ");
    scanf("%d", &chosenId);
    getchar();

    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].id == chosenId) {
            patient->doctorId = chosenId;
            printf("Enter treatment notes: ");
            readLine(patient->treatmentNotes, sizeof(patient->treatmentNotes));

            FILE *fp = fopen("data/treatments.txt", "a");
            if (fp != NULL) {
                fprintf(fp, "PatientID:%d | Doctor:%s | Notes:%s\n",
                        patient->id, doctors[i].name, patient->treatmentNotes);
                fclose(fp);
            }

            printf("Assigned %s to %s.\n", doctors[i].name, patient->name);
            return;
        }
    }

    printf("Invalid Doctor ID.\n");
}

void allocateRoom(Patient *patient, int rooms[], int roomCount) {
    if (patient == NULL) {
        printf("Patient not found.\n");
        return;
    }

    for (int i = 0; i < roomCount; i++) {
        if (rooms[i] == 0) {
            rooms[i] = 1;
            patient->roomNumber = i + 1;
            printf("Allocated Room %d to %s.\n", patient->roomNumber, patient->name);
            return;
        }
    }

    printf("No rooms available.\n");
}

void generateBill(const Patient *patient, const Doctor doctors[], int doctorCount, Billing *bill) {
    if (patient == NULL || bill == NULL) {
        printf("Invalid patient or billing record.\n");
        return;
    }

    auto float consultation = 0.0f;
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].id == patient->doctorId) {
            consultation = doctors[i].consultationFee;
            break;
        }
    }

    auto float treatment = 0.0f;
    auto int days = 0;

    printf("Enter treatment charges: ");
    scanf("%f", &treatment);
    printf("Enter days admitted (0 if outpatient): ");
    scanf("%d", &days);
    getchar();

    auto float roomCost = (patient->roomNumber > 0) ? (days * DAILY_ROOM_RATE) : 0.0f;
    auto float subtotal = consultation + treatment + roomCost;
    auto float tax = subtotal * TAX_RATE;
    auto float total = subtotal + tax;

    bill->patientId = patient->id;
    bill->consultationFee = consultation;
    bill->treatmentCharge = treatment;
    bill->daysAdmitted = days;
    bill->roomCharge = roomCost;
    bill->tax = tax;
    bill->totalAmount = total;

    FILE *fp = fopen("data/bills.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "PatientID:%d | Consult:%.2f | Treatment:%.2f | Room:%.2f | Tax:%.2f | Total:%.2f\n",
                bill->patientId, bill->consultationFee, bill->treatmentCharge,
                bill->roomCharge, bill->tax, bill->totalAmount);
        fclose(fp);
    }

    printf("\n--- %s Bill ---\n", HOSPITAL_NAME);
    printf("Patient: %s (ID: %d)\n", patient->name, patient->id);
    printf("Consultation: %.2f\n", bill->consultationFee);
    printf("Treatment:    %.2f\n", bill->treatmentCharge);
    printf("Room (%d d):  %.2f\n", bill->daysAdmitted, bill->roomCharge);
    printf("Tax:          %.2f\n", bill->tax);
    printf("Total:        %.2f\n", bill->totalAmount);
}
