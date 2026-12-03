#include<stdio.h>
#include<stdlib.h>

#define NUM_ROWS 5
#define NUM_COLUMNS_ONE 3
#define NUM_COLUMNS_TWO 8

int main(void)
{
	//variable declaration
	int* iArray_hk[NUM_ROWS]; //a 2d array which will have 5 rows and number of columns can be decided later
	int i_hk, j_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("*************First memory allocation to 2D array*************\n");
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		iArray_hk[i_hk] = (int*)malloc(NUM_COLUMNS_ONE * sizeof(int));
		if (iArray_hk[i_hk] == NULL)
		{
			printf("Failed to allocate memory to row %d of 2D integer array!", i_hk);
			exit(0);
		}
		else
		{
			printf("Memory allocation to row %d of 2D integer array succeded!\n", i_hk);
		}
	}

	//assigning values to 2d array
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		for (j_hk = 0; j_hk < NUM_COLUMNS_ONE; j_hk++)
		{
			iArray_hk[i_hk][j_hk] = (i_hk + 1) * (j_hk + 1);
		}
	}

	//displaying 2d array
	printf("Displaying 2D array : \n");
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		for (j_hk = 0; j_hk < NUM_COLUMNS_ONE; j_hk++)
		{
			printf("iArray_hk[%d][%d] = %d\n", i_hk, j_hk, iArray_hk[i_hk][j_hk]);
		}
		printf("\n\n");
	}

	//freeing memory
	for (i_hk = (NUM_ROWS - 1); i_hk >= 0; i_hk--)
	{
		if (iArray_hk[i_hk])
		{
			free(iArray_hk[i_hk]);
			iArray_hk[i_hk] = NULL;
			printf("Deallocated memory for row %d of 2D array", i_hk);
		}
	}

	printf("*************Second memory allocation to 2D array*************\n");
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		iArray_hk[i_hk] = (int*)malloc(NUM_COLUMNS_TWO * sizeof(int));
		if (iArray_hk[i_hk] == NULL)
		{
			printf("Failed to allocate memory to row %d of 2D integer array!", i_hk);
			exit(0);
		}
		else
		{
			printf("Memory allocation to row %d of 2D integer array succeded!\n", i_hk);
		}
	}

	//assigning values to 2d array
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		for (j_hk = 0; j_hk < NUM_COLUMNS_TWO; j_hk++)
		{
			iArray_hk[i_hk][j_hk] = (i_hk + 1) * (j_hk + 1);
		}
	}

	//displaying 2d array
	printf("Displaying 2D array : \n");
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		for (j_hk = 0; j_hk < NUM_COLUMNS_TWO; j_hk++)
		{
			printf("iArray_hk[%d][%d] = %d\n", i_hk, j_hk, iArray_hk[i_hk][j_hk]);
		}
		printf("\n\n");
	}

	//freeing memory
	for (i_hk = (NUM_ROWS - 1); i_hk >= 0; i_hk--)
	{
		if (iArray_hk[i_hk])
		{
			free(iArray_hk[i_hk]);
			iArray_hk[i_hk] = NULL;
			printf("Deallocated memory for row %d of 2D array", i_hk);
		}
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}