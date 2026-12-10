#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Student {
    char usn[20];
    char name[50];
    char branch[20];
    int sem;
    struct Student *next;
};

struct Student *head = NULL;

void insertEnd() {
    struct Student *newNode = (struct Student*)malloc(sizeof(struct Student));
    struct Student *temp;

    printf("Enter USN: ");
    scanf("%s", newNode->usn);
    printf("Enter Name: ");
    scanf(" %[^\n]", newNode->name);
    printf("Enter Branch: ");
    scanf("%s", newNode->branch);
    printf("Enter Semester: ");
    scanf("%d", &newNode->sem);
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    } else {
        temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    printf("Student record inserted.\n");
}

void displayAll() {
    struct Student *temp = head;
    if (temp == NULL) {
        printf("No student records found.\n");
        return;
    }
    printf("\nUSN\t\tName\t\tBranch\tSem\n");
    while (temp != NULL) {
        printf("%s\t%s\t%s\t%d\n", temp->usn, temp->name, temp->branch, temp->sem);
        temp = temp->next;
    }
}

void deleteByUSN() {
    char target[20];
    struct Student *temp = head, *prev = NULL;

    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    printf("Enter USN to delete: ");
    scanf("%s", target);

    while (temp != NULL && strcmp(temp->usn, target) != 0) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("USN not found.\n");
        return;
    }

    if (prev == NULL)
        head = temp->next;
    else
        prev->next = temp->next;

    free(temp);
    printf("Record deleted.\n");
}

int main() {
    int choice;
    do {
        printf("\n1.Insert End  2.Display All  3.Delete by USN  4.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: insertEnd(); break;
            case 2: displayAll(); break;
            case 3: deleteByUSN(); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
    return 0;
}