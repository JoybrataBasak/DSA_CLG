#include <stdio.h>

struct Term
{
    int coeff;
    int exp;
};

long long expEval(int base, int pow)
{
    long long ans = 1;
    for (int i = 0; i < pow; i++)
    {
        ans *= base;
    }

    return ans;
}

int main()
{
    int n;
    printf("Enter no of terms in the polynomial : ");
    scanf("%d", &n);

    struct Term p[n];
    printf("Enter the polynomial : \n");
    for (int i = 0; i < n; i++)
    {
        scanf("%d %d", &p[i].coeff, &p[i].exp);
    }

    int val;
    printf("Enter the value : ");
    scanf("%d", &val);

    long long eval = 0;
    for (int i = 0; i < n; i++)
    {
        eval += p[i].coeff * expEval(val, p[i].exp);
    }

    printf("The value of the polynomial is : %lld", eval);
}