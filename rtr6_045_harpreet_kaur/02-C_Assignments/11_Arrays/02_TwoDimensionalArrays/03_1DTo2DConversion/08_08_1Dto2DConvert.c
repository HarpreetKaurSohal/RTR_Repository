#include<stdio.h>

#define NUM_ROWS 5
#define NUM_COLUMNS 3

int main(void)
{
	//variable declaration
	int iArray_2D_hk[NUM_ROWS][NUM_COLUMNS];
	int iArray_1D_hk[NUM_ROWS * NUM_COLUMNS];
	int i_hk, j_hk;
	int num_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter elements of your choice to fill up the integer 2d array: \n");
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		printf("For row number % d : \n", (i_hk + 1));
		for (j_hk = 0; j_hk < NUM_COLUMNS; j_hk++)
		{
			printf("Enter element number %d : \n", (j_hk + 1));
			scanf("%d", &num_hk);
			iArray_2D_hk[i_hk][j_hk] = num_hk;
		}
		printf("\n\n");
	}

	printf("2D Array of Integers: \n");
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		printf("***************Row %d***************\n", (i_hk + 1));
		for (j_hk = 0; j_hk < NUM_COLUMNS; j_hk++)
		{
			printf("iArray_2D[%d][%d] %d : \n", i_hk, j_hk, iArray_2D_hk[i_hk][j_hk]);
		}
		printf("\n\n");
	}

	//converting 2D integer array to 1D integer array
	for (i_hk = 0; i_hk < NUM_ROWS; i_hk++)
	{
		for (j_hk = 0; j_hk < NUM_COLUMNS; j_hk++)
		{
			iArray_1D_hk[(i_hk * NUM_COLUMNS) + j_hk] = iArray_2D_hk[i_hk][j_hk];
		}
	}
	printf("\n\n");
	printf("1D array of integers : \n\n");
	for (i_hk = 0; i_hk < (NUM_ROWS * NUM_COLUMNS); i_hk++)
	{
		printf("iArray_1D_hk[%d] = %d\n", i_hk, iArray_1D_hk[i_hk]);
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}