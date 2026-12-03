#include <stdio.h>

int main(void)
{
    //variable declaration
    int age;

    //code
    printf("\n\n");
    printf("*******************************************************************\n");
    printf("RTR2024-045, Harpreet Kaur");
    printf("\n\n");

    printf("Enter Age: ");
    scanf("%d", &age);
    printf("\n\n");

    if (age >= 18)
    {
        printf("Entering if-block...\n");
        printf("You Are Eligible For Voting !!!\n\n");
    }
    else
    {
        printf("Entering else-block...\n");
        printf("You Are NOT Eligible For Voting !!!\n\n");
    }
    printf("Bye !!!");

    printf("\n\n");
    printf("*******************************************************************");
    printf("\n\n");
    return (0);
}
