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
int n;
void init_queue(Q *p)
{
    p->MS = n;
    p->front = p->rear = -1;
    p->a = (int *)malloc(sizeof(int) * (p->MS));
    if (p->a == NULL)
    {
        printf("dynamic allocation failed");
        exit(1);
    }
}
void enqueue(Q *p, int x)
{
    if (p->rear == p->MS - 1)
    {
        printf("queue is full");
        return;
    }
    else
    {
        p->rear++;
        p->a[p->rear] = x;
    }
}
int dequeue(Q *p)
{
    int x = -1;
    if (p->front == p->rear)
    {
        printf("queue is empty");
        return -1;
    }
    else
    {
        p->front++;
        x = p->a[p->front];
    }
    return x;
}
typedef struct stack
{
    int *a;
    int MS;
    int top;
} ST;
ST s;
void init_stack(ST *s)
{
    s->top = -1;
    s->MS = n;
    s->a = (int *)malloc(sizeof(int) * (s->MS));
    if (s->a == NULL)
    {
        printf("memory allocation failed\n");
        exit(1);
    }
}
void push(ST *s, int n)
{
    if (s->top == s->MS - 1)
    {
        printf("stack overflow");
        return;
    }
    s->top++;
    s->a[s->top] = n;
}
int pop(ST *s)
{
    if (s->top == -1)
    {
        printf("Stack underflow");
        return -1;
    }
    int x = s->a[s->top];
    s->top--;
    return x;
}
void reverse(Q *q)
{
    printf("The reversed queue is : \n");
    for (int i = q->front + 1; i <= q->rear; i++)
    {
        push(&s, q->a[i]);
    }
    for (int i = q->front + 1; i <= q->rear; i++)
    {
        q->a[i] = pop(&s);
    }
}
void display(Q p)
{
    for (int i = p.front + 1; i <= p.rear; i++)
    {
        printf("%d ", p.a[i]);
    }
    printf("\n");
}
int main()
{
    printf("Enter the size of queue:");
    scanf("%d", &n);

    init_queue(&q);
    init_stack(&s);
    printf("\n =============Linear Queue Menu============\n");
    printf("\n1. Insertion.");
    printf("\n2. Deletion.");
    printf("\n3.Reverse the Queue\n");
    printf("\n4.Exit from the menu.\n");
    while (1)
    {
        int choice;
        printf("\nEnter a choice : ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            int val;
            printf("Enter the value to be inserted : ");
            scanf("%d", &val);

            enqueue(&q, val);
            break;
        case 2:
            printf("The deleted element is %d : ", dequeue(&q));
            break;
        case 3:
            reverse(&q);
            display(q);
            break;
        case 4:
            printf("\nExiting from the menu....\n");
            return 0;
        default:
            printf("Invalid choice");
        }
    }
}