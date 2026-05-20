#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
typedef struct queue
{
    int *a;
    int MS;
    int front, rear;
} Q;
Q q;
void init(Q *p)
{
    int n;
    printf("Enter the size of queue:");
    scanf("%d", &n);
    p->MS = n;
    p->front = p->rear = 0;
    p->a = (int *)malloc(sizeof(int) * (p->MS));
    if (p->a == NULL)
    {
        printf("dynamic allocation failed");
        exit(1);
    }
}
int isEmpty(Q *p)
{
    if ((p->front + 1) % (p->MS) == p->rear)
        return 1;
    else
        return 0;
}
int isFull(Q *p)
{
    if ((p->rear + 1) % (p->MS) == p->front)
        return 1;
    else
        return 0;
}
void enqueue(Q *p, int x)
{
    if (isFull(p))
    {
        printf("queue is full");
        return;
    }
    else
    {
        p->rear = (p->rear + 1) % (p->MS);
        p->a[p->rear] = x;
    }
}
int dequeue(Q *p)
{
    int x = -1;
    if (isEmpty(p))
    {
        printf("queue is empty");
        return -1;
    }
    else
    {
        p->front = (p->front + 1) % (p->MS);
        x = p->a[p->front];
    }
    return x;
}
void countElements(Q *p)
{
    int cnt = 0;
    for (int i = p->front + 1; i <= p->rear; i++)
    {
        cnt++;
    }
    printf("The No of elements in the Circular Queue is : %d", cnt);
}

void display(Q p)
{
    if (isEmpty(&p))
        printf("\nThe Queue is empty.\n");
    else
    {
        for (int i = p.front + 1; i <= p.rear; i++)
        {
            printf("%d ", p.a[i]);
        }
    }

    printf("\n");
}
int main()
{
    printf("\n =============Linear Queue Menu============\n");
    printf("\n1. Construct a Circular queue ");
    printf("\n2. Insertion.");
    printf("\n3. Deletion.");
    printf("\n4. Check number of elements.");
    printf("\n5. Display the Circular Queue.");
    printf("\n6. To exit from the Menu\n");

    while (1)
    {
        printf("\nEnter a choice : ");
        int choice;
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            init(&q);
            break;
        case 2:
            int val;
            printf("Enter a value to insert : ");
            scanf("%d", &val);
            enqueue(&q, val);
            break;
        case 3:
            dequeue(&q);
            break;
        case 4:
            countElements(&q);
            break;
        case 5:
            display(q);
            break;
        case 6:
            printf("\nExiting from the Menu.....\n");
            return 0;

        default:
            printf("\nInvalid input\n");
        }
    }
}