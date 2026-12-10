#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10

struct Employee {
    int empno;
    char name[50];
    char designation[50];
    char department[30];
    struct Employee *next;
};

struct Employee *table[SIZE];

int hash(int empno) {
    return empno % SIZE;
}

void addEmployee() {
    struct Employee *p = (struct Employee*)malloc(sizeof(struct Employee));
    int idx;

    printf("Enter Employee Number: ");
    scanf("%d", &p->empno);
    printf("Enter Name: ");
    scanf(" %[^\n]", p->name);
    printf("Enter Designation: ");
    scanf(" %[^\n]", p->designation);
    printf("Enter Department: ");
    scanf(" %[^\n]", p->department);

    idx = hash(p->empno);
    p->next = table[idx];
    table[idx] = p;
    printf("Employee added.\n");
}

void searchEmployee() {
    int empno, idx;
    struct Employee *t;

    printf("Enter Employee Number to search: ");
    scanf("%d", &empno);

    idx = hash(empno);
    t = table[idx];
    while (t != NULL) {
        if (t->empno == empno) {
            printf("Found -> Emp No: %d | Name: %s | Designation: %s | Dept: %s\n",
                   t->empno, t->name, t->designation, t->department);
            return;
        }
        t = t->next;
    }
    printf("Employee not found.\n");
}

void deleteEmployee() {
    int empno, idx;
    struct Employee *t, *prev = NULL;

    printf("Enter Employee Number to delete: ");
    scanf("%d", &empno);

    idx = hash(empno);
    t = table[idx];
    while (t != NULL) {
        if (t->empno == empno) {
            if (prev == NULL)
                table[idx] = t->next;
            else
                prev->next = t->next;
            free(t);
            printf("Employee deleted.\n");
            return;
        }
        prev = t;
        t = t->next;
    }
    printf("Employee not found.\n");
}

void displayDepartment() {
    char dept[30];
    int i, found = 0;
    struct Employee *t;

    printf("Enter Department: ");
    scanf(" %[^\n]", dept);

    for (i = 0; i < SIZE; i++) {
        t = table[i];
        while (t != NULL) {
            if (strcmp(t->department, dept) == 0) {
                printf("%d\t%s\t%s\t%s\n", t->empno, t->name, t->designation, t->department);
                found = 1;
            }
            t = t->next;
        }
    }
    if (!found)
        printf("No employees in this department.\n");
}

int main() {
    int choice, i;
    for (i = 0; i < SIZE; i++)
        table[i] = NULL;

    do {
        printf("\n1.Add  2.Search  3.Delete  4.Dept List  5.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addEmployee(); break;
            case 2: searchEmployee(); break;
            case 3: deleteEmployee(); break;
            case 4: displayDepartment(); break;
            case 5: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 5);
    return 0;
}