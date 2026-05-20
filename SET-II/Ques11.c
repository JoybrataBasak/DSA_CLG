#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
    int data;
    struct Node *prev;
    struct Node *next;
} ND;

ND *head = NULL;

ND *createNode(int value)
{
    ND *newNode = (ND *)malloc(sizeof(ND));
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void insertAtPosition(int value, int pos)
{
    ND *newNode = createNode(value);

    if (pos == 1)
    {
        newNode->next = head;

        if (head != NULL)
            head->prev = newNode;

        head = newNode;
        return;
    }

    ND *temp = head;
    int i;

    for (i = 1; temp != NULL && i < pos - 1; i++)
    {
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Invalid Position!\n");
        free(newNode);
        return;
    }

    newNode->next = temp->next;
    newNode->prev = temp;

    if (temp->next != NULL)
        temp->next->prev = newNode;

    temp->next = newNode;
}

void deleteAtPosition(int pos)
{
    if (head == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    ND *temp = head;

    if (pos == 1)
    {
        head = temp->next;

        if (head != NULL)
            head->prev = NULL;

        free(temp);
        return;
    }

    int i;
    for (i = 1; temp != NULL && i < pos; i++)
    {
        temp = temp->next;
    }

    if (temp == NULL)
    {
        printf("Invalid Position!\n");
        return;
    }

    if (temp->prev != NULL)
        temp->prev->next = temp->next;

    if (temp->next != NULL)
        temp->next->prev = temp->prev;

    free(temp);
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
    ND *temp = head;

    if (temp == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    printf("Linked List: ");

    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->next;
    }

    printf("\n");
}

void printReverse()
{
    ND *temp = head;

    if (temp == NULL)
    {
        printf("List is empty!\n");
        return;
    }

    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    printf("Reverse Order: ");

    while (temp != NULL)
    {
        printf("%d ", temp->data);
        temp = temp->prev;
    }

    printf("\n");
}

void reverseList()
{
    ND *temp = NULL;
    ND *current = head;

    while (current != NULL)
    {
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;
        current = current->prev;
    }

    if (temp != NULL)
        head = temp->prev;

    printf("List reversed successfully!\n");
}

int main()
{
    int choice, value, pos;
    printf("\n----- Doubly Linked List Menu -----\n");
    printf("1. Insert at Position\n");
    printf("2. Delete from Position\n");
    printf("3. Count Nodes\n");
    printf("4. Display List\n");
    printf("5. Print Reverse\n");
    printf("6. Reverse List\n");
    printf("7. Exit\n");

    while (1)
    {
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter value: ");
            scanf("%d", &value);
            printf("Enter position: ");
            scanf("%d", &pos);
            insertAtPosition(value, pos);
            break;

        case 2:
            printf("Enter position to delete: ");
            scanf("%d", &pos);
            deleteAtPosition(pos);
            break;

        case 3:
            printf("Total Nodes = %d\n", countNodes());
            break;

        case 4:
            display();
            break;

        case 5:
            printReverse();
            break;

        case 6:
            reverseList();
            break;

        case 7:
            printf("Exiting Program...\n");
            exit(0);

        default:
            printf("Invalid Choice!\n");
        }
    }

    return 0;
}
