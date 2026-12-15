#ifndef HOSPITAL_H
#define HOSPITAL_H

#define MAX_PATIENTS 100
#define MAX_DOCTORS 10
#define MAX_ROOMS 20

extern const char *HOSPITAL_NAME;
extern const float DAILY_ROOM_RATE;
extern const float TAX_RATE;

typedef union {
    char mobile[16];
    char emergencyLandline[16];
} ContactInfo;

typedef struct {
    int id;
    char name[64];
    int age;
    int contactType; /* 1 = mobile, 2 = emergency landline */
    ContactInfo contact;
    int doctorId;
    int roomNumber;
    char treatmentNotes[128];
} Patient;

typedef struct {
    int id;
    char name[64];
    char specialty[48];
    float consultationFee;
} Doctor;

typedef struct {
    int patientId;
    float consultationFee;
    float treatmentCharge;
    int daysAdmitted;
    float roomCharge;
    float tax;
    float totalAmount;
} Billing;

void initDoctors(Doctor doctors[], int count);
int registerPatient(Patient patients[], int maxCount);
Patient *findPatientById(Patient patients[], int count, int targetId);
void assignDoctor(Patient *patient, const Doctor doctors[], int doctorCount);
void allocateRoom(Patient *patient, int rooms[], int roomCount);
void generateBill(const Patient *patient, const Doctor doctors[], int doctorCount, Billing *bill);
int getRegisteredPatientCount(void);

#endif
