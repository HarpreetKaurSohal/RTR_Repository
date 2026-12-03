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
	for (i_hk = 0; i_hk < NUM_ELEMENTS; i_hk++)
	{
		sum_hk = sum_hk + iArray_hk[i_hk];
	}

	printf("\n\n");
	printf("Sum of all elements in array = %d\n", sum_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}