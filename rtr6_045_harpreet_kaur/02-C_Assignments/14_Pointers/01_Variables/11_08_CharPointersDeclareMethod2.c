#include <stdio.h>

int main(void)
{
	//variable declaration
	char ch_hk;
	char* ptr = NULL;

	//code
	ch_hk = 'H';

	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("************* BEFORE ptr = &num ************\n");
	printf("Value of num_hk = %c\n", ch_hk);
	printf("Address of num_hk = %p\n", &ch_hk);
	printf("Value at address of num_hk = %c\n\n", *(&ch_hk));

	//assigning address of variable num to pointer variable ptr
	//ptr now contains address of num hence ptr is SAME as &num
	ptr = &ch_hk;

	printf("************* AFTER ptr = &num ************\n");
	printf("Value of num_hk = %c\n", ch_hk);
	printf("Address of num_hk = %p\n", ptr);
	printf("Value at address of num_hk = %c\n\n", *ptr);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}