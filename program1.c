#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Book
{
    int id;
    char title[50];
    char author[50];
    float price;
    char status[15];
};

struct Book *b = NULL;
int n = 0;

/* Clears leftover newline or invalid characters from input buffer */
void clearBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void create()
{
    int i;
    printf("Enter number of books: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        clearBuffer();
        printf("Invalid number of books.\n");
        n = 0;
        return;
    }
    clearBuffer();

    if (b != NULL)
        free(b);

    b = (struct Book *)malloc(n * sizeof(struct Book));
    if (b == NULL)
    {
        printf("Memory allocation failed!\n");
        n = 0;
        return;
    }

    for (i = 0; i < n; i++)
    {
        printf("\n--- Book %d ---\n", i + 1);

        printf("Enter ID: ");
        scanf("%d", &b[i].id);
        clearBuffer();

        printf("Enter Title: ");
        fgets(b[i].title, sizeof(b[i].title), stdin);
        b[i].title[strcspn(b[i].title, "\n")] = '\0';

        printf("Enter Author: ");
        fgets(b[i].author, sizeof(b[i].author), stdin);
        b[i].author[strcspn(b[i].author, "\n")] = '\0';

        printf("Enter Price: ");
        scanf("%f", &b[i].price);
        clearBuffer();

        strcpy(b[i].status, "Available");
    }
    printf("\n%d book(s) added successfully.\n", n);
}

void display()
{
    int i, found = 0;
    if (b == NULL || n == 0)
    {
        printf("\nNo books in library. Please choose Option 1 first.\n");
        return;
    }

    printf("\nAvailable Books:\n");
    for (i = 0; i < n; i++)
    {
        if (strcmp(b[i].status, "Available") == 0)
        {
            printf("\nID     : %d", b[i].id);
            printf("\nTitle  : %s", b[i].title);
            printf("\nAuthor : %s", b[i].author);
            printf("\nPrice  : %.2f", b[i].price);
            printf("\nStatus : %s\n", b[i].status);
            found = 1;
        }
    }

    if (!found)
        printf("No available books at the moment (all books may be issued).\n");
}

void search()
{
    int id, i;
    if (b == NULL || n == 0)
    {
        printf("\nNo books in library. Please choose Option 1 first.\n");
        return;
    }

    printf("Enter Book ID to search: ");
    scanf("%d", &id);
    clearBuffer();

    for (i = 0; i < n; i++)
    {
        if (b[i].id == id)
        {
            printf("\nBook Found:");
            printf("\nID     : %d", b[i].id);
            printf("\nTitle  : %s", b[i].title);
            printf("\nAuthor : %s", b[i].author);
            printf("\nPrice  : %.2f", b[i].price);
            printf("\nStatus : %s\n", b[i].status);
            return;
        }
    }
    printf("Book with ID %d not found.\n", id);
}

void issueBook()
{
    int id, i;
    if (b == NULL || n == 0)
    {
        printf("\nNo books in library. Please choose Option 1 first.\n");
        return;
    }

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);
    clearBuffer();

    for (i = 0; i < n; i++)
    {
        if (b[i].id == id)
        {
            if (strcmp(b[i].status, "Available") == 0)
            {
                strcpy(b[i].status, "Issued");
                printf("Book issued successfully.\n");
            }
            else
            {
                printf("Book is already issued.\n");
            }
            return;
        }
    }
    printf("Book with ID %d not found.\n", id);
}

void returnBook()
{
    int id, i;
    if (b == NULL || n == 0)
    {
        printf("\nNo books in library. Please choose Option 1 first.\n");
        return;
    }

    printf("Enter Book ID to return: ");
    scanf("%d", &id);
    clearBuffer();

    for (i = 0; i < n; i++)
    {
        if (b[i].id == id)
        {
            if (strcmp(b[i].status, "Issued") == 0)
            {
                strcpy(b[i].status, "Available");
                printf("Book returned successfully.\n");
            }
            else
            {
                printf("Book is already available.\n");
            }
            return;
        }
    }
    printf("Book with ID %d not found.\n", id);
}

int main()
{
    int choice;

    do
    {
        printf("\n===== LIBRARY MENU =====\n");
        printf("1. Add Book Records\n");
        printf("2. Display All Book Records\n");
        printf("3. Search Book by ID\n");
        printf("4. Issue a Book\n");
        printf("5. Return a Book\n");
        printf("6. Exit\n");

        printf("Enter choice: ");
        if (scanf("%d", &choice) != 1)
        {
            clearBuffer();
            printf("Invalid input! Please enter a number (1-6).\n");
            choice = 0;
            continue;
        }
        clearBuffer();

        switch (choice)
        {
            case 1: create(); break;
            case 2: display(); break;
            case 3: search(); break;
            case 4: issueBook(); break;
            case 5: returnBook(); break;
            case 6: printf("Exiting...\n"); break;
            default: printf("Invalid choice! Enter 1-6.\n");
        }
    } while (choice != 6);

    free(b);
    return 0;
}