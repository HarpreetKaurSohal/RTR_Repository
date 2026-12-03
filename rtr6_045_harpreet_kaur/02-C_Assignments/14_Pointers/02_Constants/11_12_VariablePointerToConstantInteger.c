#include<stdio.h>

int main(void)
{
	//variable declaration
	int num_hk = 5;
	const int* ptr = NULL;

	//code
	ptr = &num_hk;
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Current Value of num = %d \n", num_hk);
	printf("Current ptr (address of num_hk) = %p\n\n", ptr);

	num_hk++;
	printf("After num++ value of num_hk = %d \n\n", num_hk);

	//below line will give error hence it is commented, because it is a variable pointer to a constant integer
	//(*ptr)++;

	ptr++;
	printf("After ptr++, value of ptr = %p\n", ptr);
	printf("Value at this new ptr = %d\n", *ptr);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}