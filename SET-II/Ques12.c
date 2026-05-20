#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *next;
} ND;

ND *top = NULL;

void push(int value)
{
    ND *newNode;

    newNode = (ND *)malloc(sizeof(ND));

    if (newNode == NULL)
    {
        printf("Stack Overflow!\n");
        return;
    }

    newNode->data = value;
    newNode->next = top;
    top = newNode;

    printf("%d pushed into stack.\n", value);
}

void pop()
{
    if (top == NULL)
    {
        printf("Stack Underflow!\n");
        return;
    }

    ND *temp = top;

    printf("Deleted element: %d\n", top->data);

    top = top->next;
    free(temp);
}

void peek()
{
    if (top == NULL)
    {
        printf("Stack is empty.\n");
    }
    else
    {
        printf("Top element: %d\n", top->data);
    }
}

void display()
{
    ND *temp;

    if (top == NULL)
    {
        printf("Stack is empty.\n");
        return;
    }

    temp = top;

    printf("Stack elements are:\n");

    while (temp != NULL)
    {
        printf("%d\n", temp->data);
        temp = temp->next;
    }
}

int main()
{
    int choice, value;
    printf("\n----- STACK MENU -----\n");
    printf("1. Push\n");
    printf("2. Pop\n");
    printf("3. Peek\n");
    printf("4. Display\n");
    printf("5. Exit\n");
    while (1)
    {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter value to push: ");
            scanf("%d", &value);
            push(value);
            break;

        case 2:
            pop();
            break;

        case 3:
            peek();
            break;

        case 4:
            display();
            break;

        case 5:
            printf("Exiting program...\n");
            exit(0);

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}