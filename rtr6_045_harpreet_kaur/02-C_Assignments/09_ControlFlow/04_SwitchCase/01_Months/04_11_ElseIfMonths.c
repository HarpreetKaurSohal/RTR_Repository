#include <stdio.h>

int main(void)
{
    //variable declaration
    int num_month;

    //code
    printf("\n\n");
    printf("*******************************************************************\n");
    printf("RTR2024-045, Harpreet Kaur");
    printf("\n\n");

    printf("Enter Number Of Month (1 to 12): ");
    scanf("%d", &num_month);

    printf("\n\n");

    if (num_month == 1)
    {
        printf("Month Number %d is JANUARY !!\n\n", num_month);
    }
    else if (num_month == 2)
    {
        printf("Month Number %d is FEBRUARY !!\n\n", num_month);
    }
    else if (num_month == 3)
    {
        printf("Month Number %d is MARCH !!\n\n", num_month);
    }
    else if (num_month == 4)
    {
        printf("Month Number %d is APRIL !!\n\n", num_month);
    }
    else if (num_month == 5)
    {
        printf("Month Number %d is MAY !!\n\n", num_month);
    }
    else if (num_month == 6)
    {
        printf("Month Number %d is JUNE !!\n\n", num_month);
    }
    else if (num_month == 7)
    {
        printf("Month Number %d is JULY !!\n\n", num_month);
    }
    else if (num_month == 8)
    {
        printf("Month Number %d is AUGUST !!\n\n", num_month);
    }
    else if (num_month == 9)
    {
        printf("Month Number %d is SEPTEMBER !!\n\n", num_month);
    }
    else if (num_month == 10)
    {
        printf("Month Number %d is OCTOBER !!\n\n", num_month);
    }
    else if (num_month == 11)
    {
        printf("Month Number %d is NOVEMBER !!\n\n", num_month);
    }
    else if (num_month == 12)
    {
        printf("Month Number %d is DECEMBER !!\n\n", num_month);
    }
    else
    {
        printf("Invalid Month Number Entered !!\n\n");
    }

    printf("If-Else If Ladder Complete\n\n");

    printf("\n\n");
    printf("*******************************************************************");
    printf("\n\n");

    return 0;
}
