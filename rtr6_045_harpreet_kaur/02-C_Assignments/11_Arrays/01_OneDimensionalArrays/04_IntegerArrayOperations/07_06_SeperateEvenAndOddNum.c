#include<stdio.h>

#define NUM_ELEMENTS 10

int main(void)
{
	//variable declaration
	int iArray_hk[NUM_ELEMENTS];
	int i_hk, num_hk, sum_hk = 0;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter integer elements for array: \n\n");
	for (i_hk = 0; i_hk < NUM_ELEMENTS; i_hk++)
	{
		scanf("%d", &num_hk);
		iArray_hk[i_hk] = num_hk;
	}

	//even numbers
	printf("\n\n");
	printf("Even numbers amoung the array elements:\n");
	for (i_hk = 0; i_hk < NUM_ELEMENTS; i_hk++)
	{
		if ((iArray_hk[i_hk] % 2) == 0)
			printf("%d\n", iArray_hk[i_hk]);
	}

	//odd numbers
	printf("\n\n");
	printf("Odd numbers amoung the array elements:\n");
	for (i_hk = 0; i_hk < NUM_ELEMENTS; i_hk++)
	{
		if ((iArray_hk[i_hk] % 2) != 0)
			printf("%d\n", iArray_hk[i_hk]);
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}