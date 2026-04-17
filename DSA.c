#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Contact {
    char name[50];
    char phone[15];
    struct Contact *prev;
    struct Contact *next;
};

struct Contact *head = NULL;
struct Contact *current = NULL;

// Create new contact node
struct Contact* createContact(char name[], char phone[]) {
    struct Contact *newNode = (struct Contact*)malloc(sizeof(struct Contact));
    strcpy(newNode->name, name);
    strcpy(newNode->phone, phone);
    newNode->prev = newNode->next = NULL;
    return newNode;
}

// Add contact
void addContact() {
    char name[50], phone[15];

    printf("Enter Name: ");
    scanf("%s", name);
    printf("Enter Phone: ");
    scanf("%s", phone);

    struct Contact *newNode = createContact(name, phone);

    if (head == NULL) {
        head = current = newNode;
    } else {
        struct Contact *temp = head;
        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newNode;
        newNode->prev = temp;
    }

    printf("Contact added successfully!\n");
}

// Display current contact
void displayCurrent() {
    if (current == NULL) {
        printf("No contacts available!\n");
        return;
    }

    printf("\n--- Current Contact ---\n");
    printf("Name: %s\n", current->name);
    printf("Phone: %s\n", current->phone);
}

// Move next
void moveNext() {
    if (current && current->next) {
        current = current->next;
        displayCurrent();
    } else {
        printf("No next contact!\n");
    }
}

// Move previous
void movePrev() {
    if (current && current->prev) {
        current = current->prev;
        displayCurrent();
    } else {
        printf("No previous contact!\n");
    }
}

// Search contact
void searchContact() {
    char name[50];
    printf("Enter name to search: ");
    scanf("%s", name);

    struct Contact *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            printf("\nContact Found!\n");
            printf("Name: %s\nPhone: %s\n", temp->name, temp->phone);
            return;
        }
        temp = temp->next;
    }

    printf("Contact not found!\n");
}

// Update contact
void updateContact() {
    char name[50];
    printf("Enter name to update: ");
    scanf("%s", name);

    struct Contact *temp = head;
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {
            printf("Enter new phone number: ");
            scanf("%s", temp->phone);
            printf("Contact updated successfully!\n");
            return;
        }
        temp = temp->next;
    }

    printf("Contact not found!\n");
}

// Delete contact
void deleteContact() {
    char name[50];
    printf("Enter name to delete: ");
    scanf("%s", name);

    struct Contact *temp = head;

    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0) {

            if (temp->prev)
                temp->prev->next = temp->next;
            else
                head = temp->next;

            if (temp->next)
                temp->next->prev = temp->prev;

            if (temp == current)
                current = temp->next ? temp->next : temp->prev;

            free(temp);
            printf("Contact deleted successfully!\n");
            return;
        }
        temp = temp->next;
    }

    printf("Contact not found!\n");
}

// Menu
int main() {
    int choice;

    do {
        printf("\n--- Telephone Contact List ---\n");
        printf("1. Add Contact\n");
        printf("2. Display Current Contact\n");
        printf("3. Next Contact\n");
        printf("4. Previous Contact\n");
        printf("5. Search Contact\n");
        printf("6. Update Contact\n");
        printf("7. Delete Contact\n");
        printf("8. Exit\n");

        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: addContact(); break;
            case 2: displayCurrent(); break;
            case 3: moveNext(); break;
            case 4: movePrev(); break;
            case 5: searchContact(); break;
            case 6: updateContact(); break;
            case 7: deleteContact(); break;
        }

    } while (choice != 8);

    return 0;
}
