#include<stdio.h>

#define NUM_ELEMENTS 10

int main(void)
{
	//variable declaration
	int iArray_hk[NUM_ELEMENTS];
	int i_hk, num_hk, j_hk, count_hk = 0;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter integer elements for array: \n");
	for (i_hk = 0; i_hk < NUM_ELEMENTS; i_hk++)
	{
		scanf("%d", &num_hk);

		if (num_hk < 0)
			num_hk = -1 * num_hk;

		iArray_hk[i_hk] = num_hk;
	}

	printf("\n\n");
	printf("Array elements are: \n");
	for (i_hk = 0; i_hk < NUM_ELEMENTS; i_hk++)
	{
		printf("%d\n", iArray_hk[i_hk]);
	}

	//seperating even numbers from array
	printf("\n\n");
	printf("Prime numbers amoung the array elements:\n");
	for (i_hk = 0; i_hk < NUM_ELEMENTS; i_hk++)
	{
		for (j_hk = 1; j_hk <= iArray_hk[i_hk]; j_hk++)
		{
			if ((iArray_hk[i_hk] % j_hk) == 0)
				count_hk++;
		}
		if (count_hk == 2)
			printf("%d\n", iArray_hk[i_hk]);

		count_hk = 0;
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}
