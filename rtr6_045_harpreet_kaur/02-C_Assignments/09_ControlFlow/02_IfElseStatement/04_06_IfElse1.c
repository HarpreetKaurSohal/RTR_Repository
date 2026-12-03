#include <stdio.h>

int main(void)
{
    //variable declaration
    int a, b, p;

    //code
    a = 9;
    b = 30;
    p = 30;

    printf("\n\n");
    printf("*******************************************************************\n");
    printf("RTR2024-045, Harpreet Kaur");
    printf("\n\n");

    if (a < b)
    {
        printf("Entering First if-block...\n");
        printf("A Is Less Than B !!!\n");
    }
    else
    {
        printf("Entering First else-block...\n");
        printf("A Is NOT Less Than B !!!\n");
    }
    printf("First if-else Pair Done !!!\n\n");
    if (b == p)
    {
        printf("Entering Second if-block...\n");
        printf("B Is NOT Equal To P !!!\n");
    }
    else
    {
        printf("Entering Second else-block...\n");
        printf("B Is Equal To P !!!\n");
    }
    printf("Second if-else Pair Done !!!");

    printf("\n\n");
    printf("*******************************************************************");
    printf("\n\n");

    return (0);
}