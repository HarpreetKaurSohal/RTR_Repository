#include <stdio.h>

int main(void)
{
	//variable declaration
	int num_hk;
	int* ptr = NULL;
	int* copy_ptr = NULL;

	//code
	num_hk = 10;
	ptr = &num_hk;

	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("************* BEFORE copy_ptr = ptr ************\n");
	printf("num_hk = %d\n", num_hk);
	printf("&num_hk = %p\n", &num_hk);
	printf("*(&num_hk) = %d\n", *(&num_hk));
	printf("ptr = %p\n", ptr);
	printf("*ptr = %d\n\n", *ptr);

	//ptr is ana int pointer variable that it can hold address of any int variable
	//if ptr = &num ptr will contain address of int variable num
	//if ptr is assigned to copy_ptr, copy_ptr will also contain address of int variable num
	//hence now both ptr an copy_ptr will point to num
	copy_ptr = ptr;

	printf("************* AFTER ptr = &num ************\n");
	printf("num_hk = %d\n", num_hk);
	printf("&num_hk = %p\n", &num_hk);
	printf("*(&num_hk) = %d\n", *(&num_hk));
	printf("ptr = %p\n", ptr);
	printf("*ptr = %d\n", *ptr);
	printf("copy_ptr = %p\n", copy_ptr);
	printf("*copy_ptr = %d\n", *copy_ptr);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}