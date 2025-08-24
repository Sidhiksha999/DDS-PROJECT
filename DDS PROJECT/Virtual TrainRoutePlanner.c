#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Station {
    char name[50];
    struct Station* next;
    struct Station* prev;
} Station;

Station* linear_head = NULL;
Station* linear_tail = NULL;
Station* current_linear_position = NULL;

Station* loop_head = NULL;
Station* current_loop_position = NULL;

Station* createStation(const char* name) {
    Station* newStation = (Station*)malloc(sizeof(Station));
    if (newStation == NULL) {
        printf("Memory allocation failed for new station!\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newStation->name, name, sizeof(newStation->name) - 1);
    newStation->name[sizeof(newStation->name) - 1] = '\0';
    newStation->next = NULL;
    newStation->prev = NULL;
    return newStation;
}

Station* searchStation(Station* head_ptr, const char* searchName) {
    if (head_ptr == NULL) return NULL;

    Station* current = head_ptr;
    if (head_ptr == loop_head) {
        do {
            if (strcmp(current->name, searchName) == 0) {
                return current;
            }
            current = current->next;
        } while (current != head_ptr);
    } else {
        while (current != NULL) {
            if (strcmp(current->name, searchName) == 0) {
                return current;
            }
            current = current->next;
        }
    }
    return NULL;
}

void addLinearStation(const char* name) {
    if (searchStation(linear_head, name) != NULL) {
        printf("Station '%s' already exists in the linear route.\n", name);
        return;
    }
    Station* newStation = createStation(name);
    if (linear_head == NULL) {
        linear_head = newStation;
        linear_tail = newStation;
    } else {
        linear_tail->next = newStation;
        newStation->prev = linear_tail;
        linear_tail = newStation;
    }
    printf("Station '%s' added to linear route.\n", name);
}

void displayLinearRoute() {
    if (linear_head == NULL) {
        printf("Linear route is empty.\n");
        return;
    }
    printf("\n--- Linear Train Route ---\n");
    Station* current = linear_head;
    while (current != NULL) {
        printf("%s", current->name);
        if (current->next != NULL) {
            printf(" <-> ");
        }
        current = current->next;
    }
    printf("\n--------------------------\n");
}

void navigateLinearRoute(const char* direction) {
    if (linear_head == NULL) {
        printf("Linear route is empty. Cannot navigate.\n");
        return;
    }

    if (current_linear_position == NULL) {
        current_linear_position = linear_head;
        printf("Starting navigation at: %s\n", current_linear_position->name);
        return;
    }

    if (strcmp(direction, "forward") == 0) {
        if (current_linear_position->next != NULL) {
            current_linear_position = current_linear_position->next;
            printf("Moved forward to: %s\n", current_linear_position->name);
        } else {
            printf("End of the linear route reached. Cannot move forward.\n");
        }
    } else if (strcmp(direction, "backward") == 0) {
        if (current_linear_position->prev != NULL) {
            current_linear_position = current_linear_position->prev;
            printf("Moved backward to: %s\n", current_linear_position->name);
        } else {
            printf("Start of the linear route reached. Cannot move backward.\n");
        }
    } else {
        printf("Invalid direction. Use 'forward' or 'backward'.\n");
    }
}

void addLoopStation(const char* name) {
    if (searchStation(loop_head, name) != NULL) {
        printf("Station '%s' already exists in the circular loop.\n", name);
        return;
    }
    Station* newStation = createStation(name);
    if (loop_head == NULL) {
        loop_head = newStation;
        loop_head->next = loop_head;
        loop_head->prev = loop_head;
    } else {
        Station* last = loop_head->prev;
        last->next = newStation;
        newStation->prev = last;
        newStation->next = loop_head;
        loop_head->prev = newStation;
    }
    printf("Station '%s' added to circular loop.\n", name);
}

void displayLoopRoute() {
    if (loop_head == NULL) {
        printf("Circular loop is empty.\n");
        return;
    }
    printf("\n--- Circular Train Loop ---\n");
    Station* current = loop_head;
    do {
        printf("%s", current->name);
        if (current->next != loop_head) {
            printf(" <-> ");
        }
        current = current->next;
    } while (current != loop_head);
    printf(" <-> (Back to %s)\n", loop_head->name);
    printf("---------------------------\n");
}

void navigateLoopRoute(const char* direction) {
    if (loop_head == NULL) {
        printf("Circular loop is empty. Cannot navigate.\n");
        return;
    }

    if (current_loop_position == NULL) {
        current_loop_position = loop_head;
        printf("Starting navigation at: %s\n", current_loop_position->name);
        return;
    }

    if (strcmp(direction, "forward") == 0) {
        current_loop_position = current_loop_position->next;
        printf("Moved forward to: %s\n", current_loop_position->name);
    } else if (strcmp(direction, "backward") == 0) {
        current_loop_position = current_loop_position->prev;
        printf("Moved backward to: %s\n", current_loop_position->name);
    } else {
        printf("Invalid direction. Use 'forward' or 'backward'.\n");
    }
}

void freeLinearRoute() {
    Station* current = linear_head;
    Station* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    linear_head = NULL;
    linear_tail = NULL;
    current_linear_position = NULL;
    printf("\nLinear route memory freed.\n");
}

void freeLoopRoute() {
    if (loop_head == NULL) return;

    Station* current = loop_head->next;
    Station* next;
    while (current != loop_head) {
        next = current->next;
        free(current);
        current = next;
    }
    free(loop_head);
    loop_head = NULL;
    current_loop_position = NULL;
    printf("Circular loop memory freed.\n");
}

int main() {
    int choice;
    char stationName[50];
    char direction[10];

    printf("--- Virtual Train Route Planner ---\n");

    do {
        printf("\n--- Main Menu ---\n");
        printf("1. Add Station to Linear Route\n");
        printf("2. Display Linear Route\n");
        printf("3. Navigate Linear Route\n");
        printf("4. Add Station to Circular Loop\n");
        printf("5. Display Circular Loop\n");
        printf("6. Navigate Circular Loop\n");
        printf("7. Reset Linear Navigation Position\n");
        printf("8. Reset Circular Navigation Position\n");
        printf("9. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                printf("Enter station name for linear route: ");
                fgets(stationName, sizeof(stationName), stdin);
                stationName[strcspn(stationName, "\n")] = 0;
                addLinearStation(stationName);
                break;

            case 2:
                displayLinearRoute();
                break;

            case 3:
                if (current_linear_position == NULL) {
                    printf("Linear navigation not started. Initializing to first station.\n");
                }
                printf("Enter navigation direction for linear route (forward/backward): ");
                fgets(direction, sizeof(direction), stdin);
                direction[strcspn(direction, "\n")] = 0;
                navigateLinearRoute(direction);
                break;

            case 4:
                printf("Enter station name for circular loop: ");
                fgets(stationName, sizeof(stationName), stdin);
                stationName[strcspn(stationName, "\n")] = 0;
                addLoopStation(stationName);
                break;

            case 5:
                displayLoopRoute();
                break;

            case 6:
                if (current_loop_position == NULL) {
                    printf("Circular navigation not started. Initializing to first station.\n");
                }
                printf("Enter navigation direction for circular loop (forward/backward): ");
                fgets(direction, sizeof(direction), stdin);
                direction[strcspn(direction, "\n")] = 0;
                navigateLoopRoute(direction);
                break;
            case 7:
                current_linear_position = NULL;
                printf("Linear navigation position reset.\n");
                break;
            case 8:
                current_loop_position = NULL;
                printf("Circular navigation position reset.\n");
                break;
            case 9:
                printf("Exiting Virtual Train Route Planner. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 9);

    freeLinearRoute();
    freeLoopRoute();
    return 0;
}
