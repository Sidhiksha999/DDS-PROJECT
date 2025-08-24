#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct Contact {
    char name[100];
    char phone[20];
    char email[100];
    struct Contact* next;
} Contact;

Contact* head = NULL;

Contact* createContact(const char* name, const char* phone, const char* email) {
    Contact* newContact = (Contact*)malloc(sizeof(Contact));
    if (newContact == NULL) {
        printf("Memory allocation failed for new contact!\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newContact->name, name, sizeof(newContact->name) - 1);
    newContact->name[sizeof(newContact->name) - 1] = '\0';
    strncpy(newContact->phone, phone, sizeof(newContact->phone) - 1);
    newContact->phone[sizeof(newContact->phone) - 1] = '\0';
    strncpy(newContact->email, email, sizeof(newContact->email) - 1);
    newContact->email[sizeof(newContact->email) - 1] = '\0';
    newContact->next = NULL;
    return newContact;
}

char* toLowerStr(const char* str) {
    if (str == NULL) return NULL;
    char* lowerStr = (char*)malloc(strlen(str) + 1);
    if (lowerStr == NULL) {
        perror("Memory allocation failed for toLowerStr");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; str[i]; i++) {
        lowerStr[i] = tolower((unsigned char)str[i]);
    }
    lowerStr[strlen(str)] = '\0';
    return lowerStr;
}

void insertContact(Contact* newContact) {
    if (newContact == NULL) return;

    char* newNameLower = toLowerStr(newContact->name);

    if (head == NULL || strcmp(newNameLower, toLowerStr(head->name)) < 0) {
        newContact->next = head;
        head = newContact;
    } else {
        Contact* current = head;
        while (current->next != NULL && strcmp(newNameLower, toLowerStr(current->next->name)) > 0) {
            current = current->next;
        }
        newContact->next = current->next;
        current->next = newContact;
    }
    free(newNameLower);
    printf("Contact '%s' added successfully.\n", newContact->name);
}

void displayContacts() {
    if (head == NULL) {
        printf("Contact book is empty.\n");
        return;
    }
    printf("\n--- Your Contacts ---\n");
    Contact* current = head;
    int count = 1;
    while (current != NULL) {
        printf("%d. Name: %s\n", count++, current->name);
        printf("   Phone: %s\n", current->phone);
        printf("   Email: %s\n", current->email);
        current = current->next;
    }
    printf("----------------------\n");
}

Contact* searchContact(const char* searchName) {
    if (head == NULL) {
        printf("Contact book is empty. Cannot search.\n");
        return NULL;
    }

    char* searchNameLower = toLowerStr(searchName);
    Contact* current = head;
    while (current != NULL) {
        char* currentNameLower = toLowerStr(current->name);
        if (strcmp(searchNameLower, currentNameLower) == 0) {
            printf("\nContact found:\n");
            printf("  Name: %s\n", current->name);
            printf("  Phone: %s\n", current->phone);
            printf("  Email: %s\n", current->email);
            free(searchNameLower);
            free(currentNameLower);
            return current;
        }
        free(currentNameLower);
        current = current->next;
    }
    printf("Contact '%s' not found.\n", searchName);
    free(searchNameLower);
    return NULL;
}

void updateContact(const char* updateName) {
    Contact* contactToUpdate = searchContact(updateName);
    if (contactToUpdate == NULL) {
        return;
    }

    printf("Enter new phone number (current: %s): ", contactToUpdate->phone);
    scanf("%s", contactToUpdate->phone);
    printf("Enter new email address (current: %s): ", contactToUpdate->email);
    scanf("%s", contactToUpdate->email);
    printf("Contact '%s' updated successfully.\n", contactToUpdate->name);
}

void deleteContact(const char* deleteName) {
    if (head == NULL) {
        printf("Contact book is empty. Cannot delete.\n");
        return;
    }

    char* deleteNameLower = toLowerStr(deleteName);
    Contact* current = head;
    Contact* prev = NULL;
    int found = 0;

    char* headNameLower = toLowerStr(head->name);
    if (strcmp(deleteNameLower, headNameLower) == 0) {
        prev = head;
        head = head->next;
        free(prev);
        free(deleteNameLower);
        free(headNameLower);
        printf("Contact '%s' deleted successfully.\n", deleteName);
        return;
    }
    free(headNameLower);

    while (current != NULL && !found) {
        char* currentNameLower = toLowerStr(current->name);
        if (strcmp(deleteNameLower, currentNameLower) == 0) {
            found = 1;
        } else {
            prev = current;
            current = current->next;
        }
        free(currentNameLower);
    }

    if (found && prev != NULL) {
        prev->next = current->next;
        free(current);
        printf("Contact '%s' deleted successfully.\n", deleteName);
    } else if (!found) {
        printf("Contact '%s' not found for deletion.\n", deleteName);
    }
    free(deleteNameLower);
}

void saveContactsToFile(const char* filename) {
    FILE* fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file for writing");
        return;
    }

    Contact* current = head;
    while (current != NULL) {
        fprintf(fp, "%s|%s|%s\n", current->name, current->phone, current->email);
        current = current->next;
    }

    fclose(fp);
    printf("Contacts saved to '%s'.\n", filename);
}

void loadContactsFromFile(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file for reading");
        return;
    }

    Contact* current = head;
    Contact* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    head = NULL;

    char line[512];
    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\n")] = 0;

        char name[100], phone[20], email[100];
        char* token;

        token = strtok(line, "|");
        if (token == NULL) continue;
        strncpy(name, token, sizeof(name) - 1);
        name[sizeof(name) - 1] = '\0';

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strncpy(phone, token, sizeof(phone) - 1);
        phone[sizeof(phone) - 1] = '\0';

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        strncpy(email, token, sizeof(email) - 1);
        email[sizeof(email) - 1] = '\0';

        Contact* newContact = createContact(name, phone, email);
        insertContact(newContact);
    }

    fclose(fp);
    printf("Contacts loaded from '%s'.\n", filename);
}

void freeContacts() {
    Contact* current = head;
    Contact* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
    head = NULL;
    printf("\nAll contact memory freed.\n");
}

int main() {
    int choice;
    char name[100], phone[20], email[100];
    const char* filename = "contacts.txt";

    printf("--- Simple C Contact Book ---\n");
    loadContactsFromFile(filename);

    do {
        printf("\n--- Menu ---\n");
        printf("1. Add Contact\n");
        printf("2. Display All Contacts\n");
        printf("3. Search Contact\n");
        printf("4. Update Contact\n");
        printf("5. Delete Contact\n");
        printf("6. Save Contacts\n");
        printf("7. Load Contacts\n");
        printf("8. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        while (getchar() != '\n');

        switch (choice) {
            case 1:
                printf("Enter Name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;

                printf("Enter Phone: ");
                fgets(phone, sizeof(phone), stdin);
                phone[strcspn(phone, "\n")] = 0;

                printf("Enter Email: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0;

                Contact* newContact = createContact(name, phone, email);
                insertContact(newContact);
                break;

            case 2:
                displayContacts();
                break;

            case 3:
                printf("Enter Name to Search: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;
                searchContact(name);
                break;

            case 4:
                printf("Enter Name to Update: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;
                updateContact(name);
                break;

            case 5:
                printf("Enter Name to Delete: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;
                deleteContact(name);
                break;

            case 6:
                saveContactsToFile(filename);
                break;

            case 7:
                loadContactsFromFile(filename);
                break;

            case 8:
                printf("Exiting Contact Book. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 8);

    freeContacts();
    return 0;
}
