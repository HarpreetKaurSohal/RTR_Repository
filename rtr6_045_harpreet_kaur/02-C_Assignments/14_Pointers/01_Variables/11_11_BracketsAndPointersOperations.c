#include<stdio.h>

int main(void)
{
	//variable declaration
	int num_hk;
	int* ptr = NULL;
	int ans_hk;

	//code
	num_hk = 5;
	ptr = &num_hk;

	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("num_hk = %d\n", num_hk);
	printf("&num_hk = %p\n", &num_hk);
	printf("*(&num_hk) = %d\n", *(&num_hk));
	printf("ptr = %p\n", ptr);
	printf("*ptr = %d\n\n", *ptr);

	//10 will be added to the address of num_hk and address will be displayed
	printf("Answer of (ptr + 10) = %p \n", (ptr + 10));

	//10 will be added to the address of num_hk and value will be displayed 
	printf("Answer of *(ptr + 10) = %d \n", *(ptr + 10));

	//10 will be added to the value at address of num_hk and value will be displayed
	printf("Answer of (*ptr + 10) = %d \n", (*ptr + 10));

	//value at address of num_hk will be incremented by 1
	++*ptr; 
	printf("Answer of ++*ptr = %d \n", *ptr);

	//value at address of num_hk will be incremented by 1
	*ptr++; //incorrect method of post incrementing bracket should be used
	printf("Answer of *ptr++ = %d \n", *ptr++);

	//value at address of num_hk will be incremented by 1
	(*ptr)++; //correct method of post incrementing bracket should be used
	printf("Answer of (*ptr)++ = %d \n", (*ptr)++);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}