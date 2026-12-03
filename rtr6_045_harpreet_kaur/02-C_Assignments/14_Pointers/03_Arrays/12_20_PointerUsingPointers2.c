#include<stdio.h>
#include<stdlib.h>

#define NUM_ROWS 5
#define NUM_COLUMNS 3

int main(void)
{
	//variable declaration
	int i_hk, j_hk;
	int** ptr_iArray = NULL;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	ptr_iArray = (int**)malloc(NUM_ROWS * sizeof(int*));
	if (ptr_iArray == NULL)
	{
		printf("Memory allocation to the 1D array of base addresses of %d rows failed!!\n", NUM_ROWS);
		exit(0);
	}
	else
	{
		printf("Memory allocation to the 1D array of base addresses of %d rows has succeeded! \n", NUM_ROWS);
	}

	//Allocating memory to each row
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		ptr_iArray[i_hk] = (int*)malloc(NUM_COLUMNS * sizeof(int));
		if (ptr_iArray == NULL)
		{
			printf("Memory allocation to the columns of row %d failed!", i_hk);
			exit(0);
		}
		else
		{
			printf("Memory allocation to the columns of row %d has succeeded! \n", i_hk);
		}
	}

	//assigning value
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		for (j_hk = 0; j_hk < NUM_COLUMNS; j_hk++)
		{
			*(*(ptr_iArray + i_hk) + j_hk) = (i_hk + 1) * (j_hk + 1);
		}
	}

	//displaying values
	printf("2D integer array elements along with addresses : \n");
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		for (j_hk = 0; j_hk < NUM_COLUMNS; j_hk++)
		{
			printf("ptr_iArray_Row[%d][%d] = %d \t at address &ptr_iArray_Row[%d][%d] : %p\n", i_hk, j_hk, ptr_iArray[i_hk][j_hk], i_hk, j_hk, &ptr_iArray[i_hk][j_hk]);
		}
		printf("\n\n");
	}

	//freeing memory
	for (i_hk = (NUM_ROWS - 1); i_hk >= 0; i_hk--)
	{
		if (*(ptr_iArray + i_hk))
		{
			free(*(ptr_iArray + i_hk)); //free each column
			*(ptr_iArray + i_hk) = NULL;
			printf("Memory allocated to row %d has been successfully freed!!\n", i_hk);
		}
	}

	if (ptr_iArray)
	{
		free(ptr_iArray);
		ptr_iArray = NULL;
		printf("Memory allocated to ptr_iArray has been released !!");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}