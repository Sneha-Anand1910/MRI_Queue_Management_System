#ifndef PATIENT_H
#define PATIENT_H

#define MAX_PATIENTS 100
#define MAX_NAME_LENGTH 50
#define TIME_LENGTH 6
#define MAX_LINE_LENGTH 200

typedef struct {
    char name[MAX_NAME_LENGTH];
    char id[20];
    char contact[15];
    char appointment_date[11];
    char appointment_time[TIME_LENGTH];
    int token_number;
    int priority;
} Patient;

typedef struct {
    Patient patients[MAX_PATIENTS];
    int front, rear, size;
} PatientQueue;

void addPatient(PatientQueue *q);
void displayQueue(PatientQueue *q);
void searchByPatientId(PatientQueue *q);
void editPatientById(PatientQueue *q);
void deletePatientById(PatientQueue *q);
void loadFromCSV(PatientQueue *q);
void saveToCSV(PatientQueue *q);
void removePastAppointments(PatientQueue *q);
void clearInputBuffer();
int isPatientIdExists(PatientQueue *q, const char *id);

#endif