#include <stdio.h>
#include "hospital.h"

int main(void) {
    Patient patients[MAX_PATIENTS];
    Doctor doctors[3];
    int rooms[MAX_ROOMS] = {0};

    initDoctors(doctors, 3);

    int choice = 0;
    do {
        printf("\n=== %s ===\n", HOSPITAL_NAME);
        printf("1. Register Patient\n");
        printf("2. Assign Doctor & Treatment\n");
        printf("3. Allocate Room\n");
        printf("4. Generate Bill\n");
        printf("5. Exit\n");
        printf("Select option: ");

        if (scanf("%d", &choice) != 1) {
            break;
        }
        getchar();

        if (choice == 1) {
            registerPatient(patients, MAX_PATIENTS);
        } else if (choice >= 2 && choice <= 4) {
            int id = 0;
            printf("Enter Patient ID: ");
            scanf("%d", &id);
            getchar();

            Patient *p = findPatientById(patients, getRegisteredPatientCount(), id);
            if (choice == 2) {
                assignDoctor(p, doctors, 3);
            } else if (choice == 3) {
                allocateRoom(p, rooms, MAX_ROOMS);
            } else {
                Billing bill;
                generateBill(p, doctors, 3, &bill);
            }
        }
    } while (choice != 5);

    return 0;
}
