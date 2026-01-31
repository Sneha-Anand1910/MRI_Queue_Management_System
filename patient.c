#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "patient.h"

// Helper function prototypes
int isValidDate(char *date);
int isValidTimeSlot(const char *time);
const char* getPriorityString(int priority);
void insertPatientByPriority(PatientQueue *q, Patient p);

int isPatientIdExists(PatientQueue *q, const char *id) {
    if (q->size == 0) return 0;
    
    int count = 0;
    int i = q->front;
    while (count < q->size) {
        if (strcmp(q->patients[i].id, id) == 0) {
            return 1;
        }
        i = (i + 1) % MAX_PATIENTS;
        count++;
    }
    return 0;
}

int isValidDate(char *date) {
    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-') {
        printf("Invalid date format. Use YYYY-MM-DD format.\n");
        return 0;
    }

    int year, month, day;
    if (sscanf(date, "%4d-%2d-%2d", &year, &month, &day) != 3) {
        printf("Invalid date format.\n");
        return 0;
    }

    struct tm tm_date = {0};
    tm_date.tm_year = year - 1900;
    tm_date.tm_mon = month - 1;
    tm_date.tm_mday = day;
    tm_date.tm_hour = 0;
    tm_date.tm_min = 0;
    tm_date.tm_sec = 0;
    tm_date.tm_isdst = -1;

    time_t epoch = mktime(&tm_date);
    if (epoch == -1) {
        printf("Invalid date values.\n");
        return 0;
    }

    return (tm_date.tm_year == year - 1900 &&
            tm_date.tm_mon == month - 1 &&
            tm_date.tm_mday == day);
}

int isValidTimeSlot(const char *time) {
    if (strlen(time) != 5 || time[2] != ':') {
        printf("Invalid format. Use HH:MM (e.g., 09:30)\n");
        return 0;
    }

    for (int i = 0; i < 5; i++) {
        if (i != 2 && !isdigit(time[i])) {
            printf("Time must contain only digits and colon\n");
            return 0;
        }
    }

    int hour = atoi(time);
    int minute = atoi(time + 3);

    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        printf("Invalid time values (00:00-23:59)\n");
        return 0;
    }

    if (hour < 7 || hour >= 20 || (hour >= 12 && hour < 14) || (hour >= 16 && hour < 18)) {
        printf("Time slot %02d:%02d is not available\n", hour, minute);
        printf("Available hours: 7:00-11:59, 14:00-15:59, 18:00-19:59\n");
        return 0;
    }

    return 1;
}

const char* getPriorityString(int priority) {
    switch(priority) {
        case 0: return "Normal";
        case 1: return "Moderate"; 
        case 2: return "Severe";
        default: return "Unknown";
    }
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void insertPatientByPriority(PatientQueue *q, Patient p) {
    if (q->size == 0) {
        q->front = q->rear = 0;
        q->patients[0] = p;
        q->size++;
        return;
    }

    // Find position to insert based on appointment time and priority
    int pos = q->rear + 1;
    for (int i = q->front; i != (q->rear + 1) % MAX_PATIENTS; i = (i + 1) % MAX_PATIENTS) {
        if (strcmp(p.appointment_time, q->patients[i].appointment_time) == 0) {
            if (p.priority > q->patients[i].priority) {
                pos = i;
                break;
            }
        } else if (strcmp(p.appointment_time, q->patients[i].appointment_time) < 0) {
            pos = i;
            break;
        }
    }

    // Shift patients to make space
    for (int i = q->rear; i >= pos; i--) {
        q->patients[(i + 1) % MAX_PATIENTS] = q->patients[i];
    }

    // Insert patient
    q->patients[pos] = p;
    q->rear = (q->rear + 1) % MAX_PATIENTS;
    q->size++;
}

void addPatient(PatientQueue *q) {
    if (q->size >= MAX_PATIENTS) {
        printf("Queue is full. Cannot add more patients.\n");
        return;
    }

    Patient p;
    p.token_number = (q->rear + 1) % MAX_PATIENTS + 1;

    printf("Enter patient name: ");
    fgets(p.name, MAX_NAME_LENGTH, stdin);
    p.name[strcspn(p.name, "\n")] = '\0';

    do {
        printf("Enter patient ID: ");
        fgets(p.id, sizeof(p.id), stdin);
        p.id[strcspn(p.id, "\n")] = '\0';
        
        if (isPatientIdExists(q, p.id)) {
            printf("Error: Patient ID '%s' already exists!\n", p.id);
        }
    } while (isPatientIdExists(q, p.id));

    printf("Enter contact number: ");
    fgets(p.contact, sizeof(p.contact), stdin);
    p.contact[strcspn(p.contact, "\n")] = '\0';

    do {
        printf("Enter appointment date (YYYY-MM-DD): ");
        fgets(p.appointment_date, sizeof(p.appointment_date), stdin);
        p.appointment_date[strcspn(p.appointment_date, "\n")] = '\0';
    } while (!isValidDate(p.appointment_date));

    // Clear any leftover input from previous operations
clearInputBuffer();

// Time input with proper handling
do {
    printf("Enter appointment time (HH:MM): ");
    if (fgets(p.appointment_time, sizeof(p.appointment_time), stdin) == NULL) {
        // Handle EOF or error
        clearInputBuffer();
        continue;
    }
    
    // Remove newline if present
    p.appointment_time[strcspn(p.appointment_time, "\n")] = '\0';
    
    if (p.appointment_time[0] == '\0') {
        printf("Time cannot be empty. Please enter time in HH:MM format.\n");
        continue;
    }
} while (!isValidTimeSlot(p.appointment_time));

    do {
        printf("Enter priority (0 = Normal, 1 = Moderate, 2 = Severe): ");
        scanf("%d", &p.priority);
        clearInputBuffer();
        if (p.priority < 0 || p.priority > 2) {
            printf("Invalid priority level. Please enter 0, 1, or 2.\n");
        }
    } while (p.priority < 0 || p.priority > 2);

    insertPatientByPriority(q, p);
    printf("Patient added successfully with token number %d!\n", p.token_number);
}

void displayQueue(PatientQueue *q) {
    if (q->size == 0) {
        printf("Queue is empty.\n");
        return;
    }

    printf("\n=== Current Queue (%d patients) ===\n", q->size);
    printf("%-5s %-20s %-10s %-15s %-12s %-8s %s\n", 
           "Token", "Name", "ID", "Contact", "Date", "Time", "Priority");
    
    int i = q->front;
    int count = 0;
    while (count < q->size) {
        Patient p = q->patients[i];
        printf("%-5d %-20s %-10s %-15s %-12s %-8s %s\n", 
               p.token_number, p.name, p.id, p.contact, 
               p.appointment_date, p.appointment_time,
               getPriorityString(p.priority));
        i = (i + 1) % MAX_PATIENTS;
        count++;
    }
}

void searchByPatientId(PatientQueue *q) {
    if (q->size == 0) {
        printf("Queue is empty.\n");
        return;
    }

    char searchId[20];
    printf("Enter patient ID to search: ");
    fgets(searchId, sizeof(searchId), stdin);
    searchId[strcspn(searchId, "\n")] = '\0';

    int found = 0;
    int i = q->front;
    int count = 0;
    while (count < q->size) {
        if (strcmp(q->patients[i].id, searchId) == 0) {
            Patient p = q->patients[i];
            printf("\n=== Patient Details ===\n");
            printf("Token No.   : %d\n", p.token_number);
            printf("Name        : %s\n", p.name);
            printf("ID          : %s\n", p.id);
            printf("Contact     : %s\n", p.contact);
            printf("Appointment : %s at %s\n", p.appointment_date, p.appointment_time);
            printf("Priority    : %s\n", getPriorityString(p.priority));
            found = 1;
            break;
        }
        i = (i + 1) % MAX_PATIENTS;
        count++;
    }

    if (!found) {
        printf("Patient with ID '%s' not found.\n", searchId);
    }
}

void editPatientById(PatientQueue *q) {
    if (q->size == 0) {
        printf("Queue is empty.\n");
        return;
    }

    char searchId[20];
    printf("Enter patient ID to edit: ");
    fgets(searchId, sizeof(searchId), stdin);
    searchId[strcspn(searchId, "\n")] = '\0';

    int found = 0;
    int i = q->front;
    int count = 0;
    while (count < q->size) {
        if (strcmp(q->patients[i].id, searchId) == 0) {
            found = 1;
            Patient *p = &q->patients[i];
            char originalId[20];
            strcpy(originalId, p->id);
            
            printf("\nCurrent details for %s:\n", p->name);
            printf("1. Name: %s\n", p->name);
            printf("2. ID: %s\n", p->id);
            printf("3. Contact: %s\n", p->contact);
            printf("4. Appointment Date: %s\n", p->appointment_date);
            printf("5. Appointment Time: %s\n", p->appointment_time);
            printf("6. Priority: %s\n", getPriorityString(p->priority));

            printf("\nEnter field number to edit (1-6, 0 to cancel): ");
            int field;
            scanf("%d", &field);
            clearInputBuffer();

            if (field == 0) return;

            switch (field) {
                case 1:
                    printf("Enter new name: ");
                    fgets(p->name, MAX_NAME_LENGTH, stdin);
                    p->name[strcspn(p->name, "\n")] = '\0';
                    break;
                case 2:
                    do {
                        printf("Enter new ID: ");
                        fgets(p->id, sizeof(p->id), stdin);
                        p->id[strcspn(p->id, "\n")] = '\0';
                        
                        if (strcmp(originalId, p->id) != 0 && isPatientIdExists(q, p->id)) {
                            printf("Error: ID '%s' already exists!\n", p->id);
                        }
                    } while (strcmp(originalId, p->id) != 0 && isPatientIdExists(q, p->id));
                    break;
                case 3:
                    printf("Enter new contact: ");
                    fgets(p->contact, sizeof(p->contact), stdin);
                    p->contact[strcspn(p->contact, "\n")] = '\0';
                    break;
                case 4:
                    do {
                        printf("Enter new appointment date (YYYY-MM-DD): ");
                        fgets(p->appointment_date, sizeof(p->appointment_date), stdin);
                        p->appointment_date[strcspn(p->appointment_date, "\n")] = '\0';
                    } while (!isValidDate(p->appointment_date));
                    break;
                case 5:
                    do {
                        printf("Enter new appointment time (HH:MM): ");
                        fgets(p->appointment_time, sizeof(p->appointment_time), stdin);
                        p->appointment_time[strcspn(p->appointment_time, "\n")] = '\0';
                        if (p->appointment_time[0] == '\0') {
                            printf("Time cannot be empty. Please enter time in HH:MM format.\n");
                            continue;
                        }
                    } while (!isValidTimeSlot(p->appointment_time));
                    break;
                case 6:
                    do {
                        printf("Enter new priority (0 = Normal, 1 = Moderate, 2 = Severe): ");
                        scanf("%d", &p->priority);
                        clearInputBuffer();
                        if (p->priority < 0 || p->priority > 2) {
                            printf("Invalid priority level. Please enter 0, 1, or 2.\n");
                        }
                    } while (p->priority < 0 || p->priority > 2);
                    break;
                default:
                    printf("Invalid field number.\n");
            }
            printf("Patient details updated successfully.\n");
            break;
        }
        i = (i + 1) % MAX_PATIENTS;
        count++;
    }

    if (!found) {
        printf("Patient with ID '%s' not found.\n", searchId);
    }
}

void deletePatientById(PatientQueue *q) {
    if (q->size == 0) {
        printf("Queue is empty.\n");
        return;
    }

    char searchId[20];
    printf("Enter patient ID to delete: ");
    fgets(searchId, sizeof(searchId), stdin);
    searchId[strcspn(searchId, "\n")] = '\0';

    int found = 0;
    int i = q->front;
    int count = 0;
    while (count < q->size) {
        if (strcmp(q->patients[i].id, searchId) == 0) {
            found = 1;
            printf("Deleting patient %s (ID: %s)...\n", q->patients[i].name, searchId);
            
            int j;
            for (j = i; j != q->rear; j = (j + 1) % MAX_PATIENTS) {
                q->patients[j] = q->patients[(j + 1) % MAX_PATIENTS];
            }
            
            if (q->size == 1) {
                q->front = 0;
                q->rear = -1;
            } else {
                q->rear = (q->rear - 1 + MAX_PATIENTS) % MAX_PATIENTS;
            }
            q->size--;
            printf("Patient deleted successfully.\n");
            break;
        }
        i = (i + 1) % MAX_PATIENTS;
        count++;
    }

    if (!found) {
        printf("Patient with ID '%s' not found.\n", searchId);
    }
}

void loadFromCSV(PatientQueue *q) {
    FILE *file = fopen("patients.csv", "r");
    if (file == NULL) {
        printf("No existing CSV file found. Starting with empty queue.\n");
        return;
    }

    q->front = 0;
    q->rear = -1;
    q->size = 0;

    char line[MAX_LINE_LENGTH];
    fgets(line, sizeof(line), file);

    while (fgets(line, sizeof(line), file) != NULL && q->size < MAX_PATIENTS) {
        Patient p;
        char *token;
        
        token = strtok(line, ",");
        if (token) strncpy(p.name, token, MAX_NAME_LENGTH);
        
        token = strtok(NULL, ",");
        if (token) strncpy(p.id, token, 20);
        
        token = strtok(NULL, ",");
        if (token) strncpy(p.contact, token, 15);
        
        token = strtok(NULL, ",");
        if (token) strncpy(p.appointment_date, token, 11);
        
        token = strtok(NULL, ",");
        if (token) strncpy(p.appointment_time, token, TIME_LENGTH);
        
        token = strtok(NULL, ",");
        if (token) p.token_number = atoi(token);
        
        token = strtok(NULL, "\n");
        if (token) p.priority = atoi(token);

        if (q->rear == -1) {
            q->front = q->rear = 0;
        } else {
            q->rear = (q->rear + 1) % MAX_PATIENTS;
        }
        q->patients[q->rear] = p;
        q->size++;
    }

    fclose(file);
    printf("Loaded %d patients from CSV.\n", q->size);
}

void saveToCSV(PatientQueue *q) {
    FILE *file = fopen("patients.csv", "w");
    if (file == NULL) {
        printf("Error creating CSV file.\n");
        return;
    }

    fprintf(file, "Name,ID,Contact,Appointment Date,Appointment Time,Token Number,Priority\n");

    int i = q->front;
    int count = 0;
    while (count < q->size) {
        Patient p = q->patients[i];
        fprintf(file, "%s,%s,%s,%s,%s,%d,%d\n",
                p.name, p.id, p.contact,
                p.appointment_date, p.appointment_time,
                p.token_number, p.priority);
        i = (i + 1) % MAX_PATIENTS;
        count++;
    }

    fclose(file);
    printf("Saved %d patients to CSV.\n", q->size);
}

void removePastAppointments(PatientQueue *q) {
    if (q->size == 0) return;

    time_t now = time(NULL);
    struct tm *today = localtime(&now);
    char today_str[11];
    strftime(today_str, sizeof(today_str), "%Y-%m-%d", today);

    int removed = 0;
    int i = q->front;
    int count = 0;

    while (count < q->size) {
        if (strcmp(q->patients[i].appointment_date, today_str) < 0) {
            int j;
            for (j = i; j != q->rear; j = (j + 1) % MAX_PATIENTS) {
                q->patients[j] = q->patients[(j + 1) % MAX_PATIENTS];
            }
            
            if (q->size == 1) {
                q->front = 0;
                q->rear = -1;
            } else {
                q->rear = (q->rear - 1 + MAX_PATIENTS) % MAX_PATIENTS;
            }
            q->size--;
            removed++;
        } else {
            i = (i + 1) % MAX_PATIENTS;
            count++;
        }
    }

    if (removed > 0) {
        printf("Removed %d past appointments.\n", removed);
    }
}