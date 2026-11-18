#include <stdio.h>
#include <stdlib.h>
#define MAX 20

int stack[MAX];
int top = -1;

void push()
{
    int item;
    if (top == MAX - 1)
    {
        printf("\nStack Overflow! Cannot push more elements.\n");
    }
    else
    {
        printf("Enter the element to be inserted: ");
        scanf("%d", &item);
        top++;
        stack[top] = item;
        printf("%d pushed onto stack.\n", item);
    }
}

void pop()
{
    if (top == -1)
    {
        printf("\nStack Underflow! Stack is empty.\n");
    }
    else
    {
        printf("\nThe popped element is: %d\n", stack[top]);
        top--;
    }
}

void display()
{
    int i;
    if (top == -1)
    {
        printf("\nStack is Empty.\n");
    }
    else
    {
        printf("\nThe stack elements are:\n");
        for (i = top; i >= 0; i--)
        {
            printf("%d\n", stack[i]);
        }
    }
}

int main()
{
    int choice;

    while (1)
    {
        printf("\n-------- STACK OPERATIONS --------\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Display\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1: push(); break;
            case 2: pop(); break;
            case 3: display(); break;
            case 4: exit(0);
            default: printf("\nInvalid choice!\n");
        }
    }
    return 0;
}