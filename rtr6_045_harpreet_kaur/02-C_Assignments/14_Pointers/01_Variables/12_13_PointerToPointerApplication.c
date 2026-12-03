#include <stdio.h>

int main(void)
{
	//variable declaration
	int num_hk;
	int* ptr = NULL;
	int** pptr = NULL;

	//code
	num_hk = 10;

	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("************* BEFORE ptr = &num ************\n");
	printf("Value of num_hk = %d\n", num_hk);
	printf("Address of num_hk = %p\n", &num_hk);
	printf("Value at address of num_hk = %d\n\n", *(&num_hk));

	//assigning address of variable num to pointer variable ptr
	//ptr now contains address of num hence ptr is SAME as &num
	ptr = &num_hk;

	printf("************* AFTER ptr = &num ************\n");
	printf("Value of num_hk = %d\n", num_hk);
	printf("Address of num_hk = %p\n", ptr);
	printf("Value at address of num_hk = %d\n\n", *ptr);

	pptr = &ptr;

	printf("************* AFTER pptr = ptr ************\n");
	printf("Value of num_hk = %d\n", num_hk);
	printf("Address of num_hk = %p\n", ptr);
	printf("Address of ptr = %p\n", pptr);
	printf("Value at address of ptr = %p\n\n", *pptr);
	printf("Value at address of num_hk = %d\n\n", **pptr);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}