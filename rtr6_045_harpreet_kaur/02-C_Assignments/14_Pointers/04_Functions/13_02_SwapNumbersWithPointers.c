#include<stdio.h>

int main(void)
{
	//function declarations
	void SwapNumbers(int *, int *);

	//variable declaration
	int a_hk, b_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter value for a_hk : \n");
	scanf("%d", &a_hk);

	printf("Enter value for b_hk : \n");
	scanf("%d", &b_hk);

	printf("\n*************BEFORE SWAPPING*************\n");
	printf("Value of a_hk = %d\n", a_hk);
	printf("Value of b_hk = %d\n", b_hk);

	SwapNumbers(&a_hk, &b_hk); //arguments passed by reference

	printf("\n*************AFTER SWAPPING*************\n");
	printf("Value of a_hk = %d\n", a_hk);
	printf("Value of b_hk = %d\n", b_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void SwapNumbers(int *x, int *y)
{
	//variable declaration
	int temp_hk;

	//code
	printf("\n*************BEFORE SWAPPING*************\n");
	printf("Value of x = %d\n", *x);
	printf("Value of y = %d\n", *y);

	temp_hk = *x;
	*x = *y;
	*y = temp_hk;

	printf("\n*************AFTER SWAPPING*************\n");
	printf("Value of x = %d\n", *x);
	printf("Value of y = %d\n", *y);
}