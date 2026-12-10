#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 10

struct Part {
    char partNo[20];
    char name[40];
    int qty;
    float price;
    struct Part *next;
};

struct Part *table[SIZE];

int hash(char *key) {
    int sum = 0, i;
    for (i = 0; key[i] != '\0'; i++)
        sum += (unsigned char)key[i];
    return sum % SIZE;
}

void addPart() {
    struct Part *p = (struct Part*)malloc(sizeof(struct Part));
    int idx;

    printf("Enter Part Number: ");
    scanf("%s", p->partNo);
    printf("Enter Part Name: ");
    scanf(" %[^\n]", p->name);
    printf("Enter Quantity: ");
    scanf("%d", &p->qty);
    printf("Enter Price: ");
    scanf("%f", &p->price);

    idx = hash(p->partNo);
    p->next = table[idx];
    table[idx] = p;
    printf("Part added.\n");
}

void searchPart() {
    char key[20];
    int idx;
    struct Part *t;

    printf("Enter Part Number to search: ");
    scanf("%s", key);

    idx = hash(key);
    t = table[idx];
    while (t != NULL) {
        if (strcmp(t->partNo, key) == 0) {
            printf("Found -> Part No: %s | Name: %s | Qty: %d | Price: %.2f\n",
                   t->partNo, t->name, t->qty, t->price);
            return;
        }
        t = t->next;
    }
    printf("Part not found.\n");
}

void deletePart() {
    char key[20];
    int idx;
    struct Part *t, *prev = NULL;

    printf("Enter Part Number to delete: ");
    scanf("%s", key);

    idx = hash(key);
    t = table[idx];
    while (t != NULL) {
        if (strcmp(t->partNo, key) == 0) {
            if (prev == NULL)
                table[idx] = t->next;
            else
                prev->next = t->next;
            free(t);
            printf("Part deleted.\n");
            return;
        }
        prev = t;
        t = t->next;
    }
    printf("Part not found.\n");
}

int main() {
    int choice, i;
    for (i = 0; i < SIZE; i++)
        table[i] = NULL;

    do {
        printf("\n1.Add Part  2.Search Part  3.Delete Part  4.Exit\nChoice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addPart(); break;
            case 2: searchPart(); break;
            case 3: deletePart(); break;
            case 4: printf("Exiting...\n"); break;
            default: printf("Invalid choice.\n");
        }
    } while (choice != 4);
    return 0;
}