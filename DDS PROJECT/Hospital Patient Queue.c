#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct Patient {
    int id;
    char name[50];
    char condition[20];
    int priority;
    time_t arrivalTime;
    int estimatedConsultTime;
    struct Patient* next;
} Patient;

Patient* criticalHead = NULL;
Patient* normalHead = NULL;

int nextPatientID = 1;

Patient* createPatient(const char* name, const char* condition, int priority, int estimatedConsultTime) {
    Patient* newPatient = (Patient*)malloc(sizeof(Patient));
    if (newPatient == NULL) {
        printf("Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    newPatient->id = nextPatientID++;
    strncpy(newPatient->name, name, sizeof(newPatient->name) - 1);
    newPatient->name[sizeof(newPatient->name) - 1] = '\0';
    strncpy(newPatient->condition, condition, sizeof(newPatient->condition) - 1);
    newPatient->condition[sizeof(newPatient->condition) - 1] = '\0';
    newPatient->priority = priority;
    newPatient->arrivalTime = time(NULL);
    newPatient->estimatedConsultTime = estimatedConsultTime;
    newPatient->next = NULL;
    return newPatient;
}

void enqueueCritical(Patient* newPatient) {
    if (criticalHead == NULL || newPatient->priority < criticalHead->priority) {
        newPatient->next = criticalHead;
        criticalHead = newPatient;
    } else {
        Patient* current = criticalHead;
        while (current->next != NULL &&
               (newPatient->priority > current->next->priority ||
               (newPatient->priority == current->next->priority && newPatient->arrivalTime > current->next->arrivalTime))) {
            current = current->next;
        }
        newPatient->next = current->next;
        current->next = newPatient;
    }
    printf("Critical patient %s (ID: %d) added to priority queue.\n", newPatient->name, newPatient->id);
}

void enqueueNormal(Patient* newPatient) {
    if (normalHead == NULL) {
        normalHead = newPatient;
    } else {
        Patient* current = normalHead;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newPatient;
    }
    printf("Normal patient %s (ID: %d) added to regular queue.\n", newPatient->name, newPatient->id);
}

Patient* dequeuePatient() {
    Patient* servedPatient = NULL;

    if (criticalHead != NULL) {
        servedPatient = criticalHead;
        criticalHead = criticalHead->next;
        printf("\nServing critical patient: ID %d, Name: %s, Priority: %d\n",
               servedPatient->id, servedPatient->name, servedPatient->priority);
    } else if (normalHead != NULL) {
        servedPatient = normalHead;
        normalHead = normalHead->next;
        printf("\nServing normal patient: ID %d, Name: %s\n",
               servedPatient->id, servedPatient->name);
    } else {
        printf("\nNo patients in either queue to serve.\n");
    }
    return servedPatient;
}

void displayQueue(Patient* head, const char* queueName) {
    Patient* current = head;
    if (current == NULL) {
        printf("  - %s queue is empty.\n", queueName);
        return;
    }
    while (current != NULL) {
        printf("  - ID: %d, Name: %s, Condition: %s, Est. Consult Time: %d min",
               current->id, current->name, current->condition, current->estimatedConsultTime);
        if (strcmp(queueName, "Critical") == 0) {
            printf(", Priority: %d", current->priority);
        }
        printf("\n");
        current = current->next;
    }
}

void calculateAndDisplayWaitTimes() {
    printf("\n--- Estimated Wait Times ---\n");
    long long current_total_consult_time_ahead = 0;

    if (criticalHead == NULL) {
        printf("Critical Queue: No patients.\n");
    } else {
        printf("Critical Queue:\n");
        Patient* current = criticalHead;
        while (current != NULL) {
            printf("  - ID: %d, Name: %s, Est. Wait: %lld min (Total time until seen: %lld min)\n",
                   current->id, current->name, current_total_consult_time_ahead,
                   current_total_consult_time_ahead + current->estimatedConsultTime);
            current_total_consult_time_ahead += current->estimatedConsultTime;
            current = current->next;
        }
    }

    if (normalHead == NULL) {
        printf("Normal Queue: No patients.\n");
    } else {
        printf("Normal Queue:\n");
        Patient* current = normalHead;
        while (current != NULL) {
            printf("  - ID: %d, Name: %s, Est. Wait: %lld min (Total time until seen: %lld min)\n",
                   current->id, current->name, current_total_consult_time_ahead,
                   current_total_consult_time_ahead + current->estimatedConsultTime);
            current_total_consult_time_ahead += current->estimatedConsultTime;
            current = current->next;
        }
    }
    printf("---------------------------\n");
}

void freeQueues() {
    Patient* current = criticalHead;
    Patient* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    criticalHead = NULL;

    current = normalHead;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    normalHead = NULL;
    printf("\nAll queue memory freed.\n");
}

int main() {
    int choice;
    char name[50];
    char condition[20];
    int priority;
    int consultTime;

    printf("--- Hospital Patient Queue Management System ---\n");

    do {
        printf("\n--- Menu ---\n");
        printf("1. Add New Patient\n");
        printf("2. Call Next Patient\n");
        printf("3. Display All Patients in Queues\n");
        printf("4. Estimate Wait Times\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter patient name: ");
                scanf("%s", name);
                printf("Enter condition (Critical/Normal): ");
                scanf("%s", condition);

                if (strcmp(condition, "Critical") == 0 || strcmp(condition, "critical") == 0) {
                    strncpy(condition, "Critical", sizeof(condition) - 1);
                    printf("Enter priority (1 for highest, e.g., 1-5): ");
                    scanf("%d", &priority);
                } else if (strcmp(condition, "Normal") == 0 || strcmp(condition, "normal") == 0) {
                    strncpy(condition, "Normal", sizeof(condition) - 1);
                    priority = 0;
                } else {
                    printf("Invalid condition entered. Please use 'Critical' or 'Normal'.\n");
                    break;
                }

                printf("Enter estimated consultation time (in minutes): ");
                scanf("%d", &consultTime);

                Patient* newPatient = createPatient(name, condition, priority, consultTime);
                if (strcmp(condition, "Critical") == 0) {
                    enqueueCritical(newPatient);
                } else {
                    enqueueNormal(newPatient);
                }
                break;

            case 2: {
                Patient* served = dequeuePatient();
                if (served != NULL) {
                    free(served);
                }
                break;
            }

            case 3:
                printf("\n--- Current Patient Queues ---\n");
                printf("Critical Queue:\n");
                displayQueue(criticalHead, "Critical");
                printf("Normal Queue:\n");
                displayQueue(normalHead, "Normal");
                printf("------------------------------\n");
                break;

            case 4:
                calculateAndDisplayWaitTimes();
                break;

            case 5:
                printf("Exiting Hospital Patient Queue System. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);

    freeQueues();
    return 0;
}
