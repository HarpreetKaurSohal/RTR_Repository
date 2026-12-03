#include <stdio.h>

int main(void)
{
	//variable declaration
	double num_hk;
	double* ptr = NULL;

	//code
	num_hk = 2.38513846;

	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("************* BEFORE ptr = &num ************\n");
	printf("Value of num_hk = %lf\n", num_hk);
	printf("Address of num_hk = %p\n", &num_hk);
	printf("Value at address of num_hk = %lf\n\n", *(&num_hk));

	//assigning address of variable num to pointer variable ptr
	//ptr now contains address of num hence ptr is SAME as &num
	ptr = &num_hk;

	printf("************* AFTER ptr = &num ************\n");
	printf("Value of num_hk = %lf\n", num_hk);
	printf("Address of num_hk = %p\n", ptr);
	printf("Value at address of num_hk = %lf\n\n", *ptr);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}