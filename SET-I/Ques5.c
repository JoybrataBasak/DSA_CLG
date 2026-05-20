#include <stdio.h>

struct Term
{
    int coeff;
    int exp;
};

int main()
{
    struct Term p1[10], p2[10], result[50];
    int n1, n2, k = 0;

    printf("Enter number of terms in first polynomial: ");
    scanf("%d", &n1);

    printf("Enter coefficient and exponent:\n");
    for (int i = 0; i < n1; i++)
    {
        scanf("%d %d", &p1[i].coeff, &p1[i].exp);
    }

    printf("\nEnter number of terms in second polynomial: ");
    scanf("%d", &n2);

    printf("Enter coefficient and exponent:\n");
    for (int i = 0; i < n2; i++)
    {
        scanf("%d %d", &p2[i].coeff, &p2[i].exp);
    }

    for (int i = 0; i < n1; i++)
    {
        for (int j = 0; j < n2; j++)
        {
            int newcoeff = p1[i].coeff * p2[j].coeff;
            int newexp = p1[i].exp + p2[j].exp;

            int found = 0;

            for (int t = 0; t < k; t++)
            {
                if (result[t].exp == newexp)
                {
                    result[t].coeff += newcoeff;
                    found = 1;
                    break;
                }
            }

            if (!found)
            {
                result[k].exp = newexp;
                result[k].coeff = newcoeff;
                k++;
            }
        }
    }

    printf("Resultant Polynomail : \n");

    for (int i = 0; i < k; i++)
    {
        if (result[i].exp == 0)
            printf("%d", result[i].coeff);
        else
            printf("%dx^%d", result[i].coeff, result[i].exp);

        if (i != k - 1)
            printf(" + ");
    }
}