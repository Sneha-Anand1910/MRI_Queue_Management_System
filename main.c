#include <stdio.h>
#include "patient.h"

int main() {
    PatientQueue queue = {.front = 0, .rear = -1, .size = 0};
    loadFromCSV(&queue);
    removePastAppointments(&queue);

    int choice;
    do {
        printf("\n=== MRI Queue Management System ===\n");
        printf("1. Add Patient\n");
        printf("2. Display Queue\n");
        printf("3. Search Patient by ID\n");
        printf("4. Edit Patient by ID\n");
        printf("5. Delete Patient by ID\n");
        printf("6. Save and Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clearInputBuffer();

        switch (choice) {
            case 1:
                addPatient(&queue);
                break;
            case 2:
                displayQueue(&queue);
                break;
            case 3:
                searchByPatientId(&queue);
                break;
            case 4:
                editPatientById(&queue);
                break;
            case 5:
                deletePatientById(&queue);
                break;
            case 6:
                saveToCSV(&queue);
                printf("Data saved to CSV. Exiting...\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 6);

    return 0;
}