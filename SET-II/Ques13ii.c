#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *next;
} ND;

ND *front = NULL;
ND *rear = NULL;

void enqueue(int value)
{
    ND *newNode;

    newNode = (ND *)malloc(sizeof(struct Node));

    newNode->data = value;

    if (front == NULL)
    {
        front = rear = newNode;
        rear->next = front;
    }
    else
    {
        rear->next = newNode;
        rear = newNode;
        rear->next = front;
    }

    printf("%d inserted into queue.\n", value);
}

void dequeue()
{
    if (front == NULL)
    {
        printf("Queue Underflow!\n");
        return;
    }

    if (front == rear)
    {
        printf("Deleted element: %d\n", front->data);

        free(front);
        front = rear = NULL;
    }
    else
    {
        ND *temp = front;

        printf("Deleted element: %d\n", front->data);

        front = front->next;
        rear->next = front;

        free(temp);
    }
}

void display()
{
    if (front == NULL)
    {
        printf("Queue is empty.\n");
        return;
    }

    ND *temp = front;

    printf("Queue elements are:\n");

    do
    {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != front);

    printf("\n");
}

int main()
{
    int choice, value;
    printf("\n----- QUEUE USING CIRCULAR LINKED LIST -----\n");
    printf("1. Enqueue\n");
    printf("2. Dequeue\n");
    printf("3. Display\n");
    printf("4. Exit\n");
    while (1)
    {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter value: ");
            scanf("%d", &value);
            enqueue(value);
            break;

        case 2:
            dequeue();
            break;

        case 3:
            display();
            break;

        case 4:
            exit(0);

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}