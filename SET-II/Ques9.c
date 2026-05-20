#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *next;
} ND;

ND *head = NULL;

void insertAtPosition(int data, int pos)
{
    ND *newNode = (ND *)malloc(sizeof(ND));
    newNode->data = data;
    newNode->next = NULL;

    if (pos == 1)
    {
        newNode->next = head;
        head = newNode;
        return;
    }

    ND *temp = head;

    for (int i = 1; i < pos - 1 && temp != NULL; i++)
    {
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Invalid Position\n");
        free(newNode);
        return;
    }

    newNode->next = temp->next;
    temp->next = newNode;
}

void deleteAtPosition(int pos)
{
    if (head == NULL)
    {
        printf("List is empty\n");
        return;
    }

    ND *temp = head;

    if (pos == 1)
    {
        head = head->next;
        free(temp);
        return;
    }

    for (int i = 1; i < pos - 1 && temp != NULL; i++)
    {
        temp = temp->next;
    }

    if (temp == NULL || temp->next == NULL)
    {
        printf("Invalid Position\n");
        return;
    }

    ND *delNode = temp->next;
    temp->next = delNode->next;

    free(delNode);
}

int countNodes()
{
    int count = 0;
    ND *temp = head;

    while (temp != NULL)
    {
        count++;
        temp = temp->next;
    }

    return count;
}

void display()
{
    struct Node *temp = head;

    if (temp == NULL)
    {
        printf("List is empty\n");
        return;
    }

    printf("Linked List: ");

    while (temp != NULL)
    {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

void printReverse(ND *temp)
{
    if (temp == NULL)
        return;

    printReverse(temp->next);
    printf("%d ", temp->data);
}

void reverseList()
{
    ND *prev = NULL;
    ND *current = head;
    ND *nextNode = NULL;

    while (current != NULL)
    {
        nextNode = current->next;
        current->next = prev;

        prev = current;
        current = nextNode;
    }

    head = prev;
}

int main()
{
    int choice, data, pos;
    printf("\n--- MENU ---\n");
    printf("1. Insert at Position\n");
    printf("2. Delete from Position\n");
    printf("3. Count Nodes\n");
    printf("4. Print Reverse\n");
    printf("5. Reverse Linked List\n");
    printf("6. Display List\n");
    printf("7. Exit\n");
    while (1)
    {
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter data: ");
            scanf("%d", &data);

            printf("Enter position: ");
            scanf("%d", &pos);

            insertAtPosition(data, pos);
            break;

        case 2:
            printf("Enter position: ");
            scanf("%d", &pos);

            deleteAtPosition(pos);
            break;

        case 3:
            printf("Number of nodes = %d\n", countNodes());
            break;

        case 4:
            printf("Reverse Order: ");
            printReverse(head);
            printf("\n");
            break;

        case 5:
            reverseList();
            printf("Linked list reversed\n");
            break;

        case 6:
            display();
            break;

        case 7:
            return 0;

        default:
            printf("Invalid choice\n");
        }
    }

    return 0;
}