#include <stdio.h>

int main()
{
    char num1[30], num2[30];
    int n1, n2;

    printf("Enter the no of digits in first number : ");
    scanf("%d", &n1);

    printf("Enter the first number : ");
    scanf("%s", num1);

    printf("Enter the no of digits in second number : ");
    scanf("%d", &n2);

    printf("Enter the second number : ");
    scanf("%s", num2);

    char result[51];
    result[50] = '\0';

    int i = n1 - 1;
    int j = n2 - 1;

    int carry = 0, sum;
    int t;

    for (t = 49; t >= 0; t--)
    {
        if (i >= 0 && j >= 0)
        {
            sum = (num1[i] - '0') + (num2[j] - '0') + carry;
        }
        else if (i >= 0)
        {
            sum = (num1[i] - '0') + carry;
        }
        else if (j >= 0)
        {
            sum = (num2[j] - '0') + carry;
        }
        else
        {
            sum = carry;
        }

        result[t] = (sum % 10) + '0';
        carry = sum / 10;

        i--;
        j--;
    }

    t = 0;
    while (result[t] == '0' && result[t + 1] != '\0')
    {
        t++;
    }

    printf("Result = ");
    puts(&result[t]);

    return 0;
}