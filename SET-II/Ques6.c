#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
typedef struct stack
{
    int *a;
    int MS;
    int top;
} ST;

ST s1;
ST s2;
int num;
void init(ST *s)
{
    s->top = -1;
    s->MS = num;
    s->a = (int *)malloc(sizeof(int) * (s->MS));
    if (s->a == NULL)
    {
        printf("memory allocation failed\n");
        exit(1);
    }
}
int isEmpty(ST *s)
{
    if (s->top == -1)
        return 1;
    else
        return 0;
}
int isFull(ST *s)
{
    if (s->top == s->MS - 1)
        return 1;
    else
        return 0;
}
void push(ST *s, int n)
{
    if (isFull(s))
    {
        printf("stack overflow");
        return;
    }
    s->top++;
    s->a[s->top] = n;
}
int pop(ST *s)
{
    if (isEmpty(s))
    {
        printf("Stack underflow");
        return -1;
    }
    int x = s->a[s->top];
    s->top--;
    return x;
}
void enqueue(int val)
{
    push(&s1, val);
}
int dequeue()
{
    int x = -1;

    if (isEmpty(&s2))
    {
        if (isEmpty(&s1))
        {
            printf("\nQueue is empty.\n");
            return x;
        }
        else
        {
            while (!isEmpty(&s1))
            {
                push(&s2, pop(&s1));
            }
        }
    }
    return pop(&s2);
}

int main()
{

    printf("\n =============Linear Queue Menu============\n");
    printf("\n1. Construct a linear queue ");
    printf("\n2. Insertion.");
    printf("\n3. Deletion.");

    while (1)
    {
        int choice;
        printf("\nEnter a choice : ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter the size of queue : ");
            scanf("%d", &num);

            init(&s1);
            init(&s2);

            printf("Queue of size %d has been created", num);
            break;

        case 2:
            int val;
            printf("Enter the value to be inserted : ");
            scanf("%d", &val);
            enqueue(val);
            break;

        case 3:
            printf("The deleted element is %d", dequeue());
            break;

        default:
            printf("Invalid input\n");
        }
    }
}