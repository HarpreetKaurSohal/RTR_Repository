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

    switch (num_month)
    {
        case 1:
            printf("Month Number %d is JANUARY !!\n\n", num_month);
            break;
        case 2:
            printf("Month Number %d is FEBRUARY !!\n\n", num_month);
            break;
        case 3:
            printf("Month Number %d is MARCH !!\n\n", num_month);
            break;
        case 4:
            printf("Month Number %d is APRIL !!\n\n", num_month);
            break;
        case 5:
            printf("Month Number %d is MAY !!\n\n", num_month);
            break;
        case 6:
            printf("Month Number %d is JUNE !!\n\n", num_month);
            break;
        case 7:
            printf("Month Number %d is JULY !!\n\n", num_month);
            break;
        case 8:
            printf("Month Number %d is AUGUST !!\n\n", num_month);
            break;
        case 9:
            printf("Month Number %d is SEPTEMBER !!\n\n", num_month);
            break;
        case 10:
            printf("Month Number %d is OCTOBER !!\n\n", num_month);
            break;
        case 11:
            printf("Month Number %d is NOVEMBER !!\n\n", num_month);
            break;
        case 12:
            printf("Month Number %d is DECEMBER !!\n\n", num_month);
            break;
        default:
            printf("Invalid Month Number Entered !!\n\n");
            break;
    }

    printf("Switch Block Complete\n\n");

    printf("\n\n");
    printf("*******************************************************************");
    printf("\n\n");

    return 0;
}
