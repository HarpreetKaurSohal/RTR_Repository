#include<stdio.h>
#include<stdlib.h>

int main(void)
{
	//variable declaration
	int** ptr_iArray = NULL;
	int i_hk, j_hk;
	int num_cols_hk, num_rows_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter number of rows: \n");
	scanf("%d", &num_rows_hk);
	printf("Enter number of columns: \n");
	scanf("%d", &num_cols_hk);

	printf("\n\n");
	printf("*************Memory allocation to 2D integer array**************\n");
	ptr_iArray = (int**)malloc(num_rows_hk * sizeof(int*));
	if (ptr_iArray == NULL)
	{
		printf("Failed to allocate memory to %d rows of 2D array\n", num_rows_hk);
		exit(0);
	}
	else
	{
		printf("Memory allocation to %d rows of 2D integer array succeeded!\n", num_rows_hk);
	}

	for (i_hk = 0; i_hk < num_rows_hk; i_hk++)
	{
		ptr_iArray[i_hk] = (int*)malloc(num_cols_hk * sizeof(int));
		if (ptr_iArray[i_hk] == NULL)
		{
			printf("Failed to allocate memory to %d rows of 2D array\n", i_hk);
			exit(0);
		}
		else
		{
			printf("Memory allocation to %d rows of 2D integer array succeeded!\n", i_hk);
		}
	}

	//filling values
	for (i_hk = 0; i_hk < num_rows_hk; i_hk++)
	{
		for (j_hk = 0; j_hk < num_cols_hk; j_hk++)
		{
			ptr_iArray[i_hk][j_hk] = (i_hk + 1) * (j_hk + 1);
		}
	}

	//displaying values
	for (i_hk = 0; i_hk < num_rows_hk; i_hk++)
	{
		printf("Base address of rows %d : ptr_iArray[%d] = %p \t at address : %p\n", i_hk, i_hk, ptr_iArray[i_hk], &ptr_iArray[i_hk]);
	}

	printf("\n\n");
	for (i_hk = 0; i_hk < num_rows_hk; i_hk++)
	{
		for (j_hk = 0; j_hk < num_cols_hk; j_hk++)
		{
			printf("ptr_iArray[%d][%d] = %d at address : %p\n", i_hk, j_hk, ptr_iArray[i_hk][j_hk], &ptr_iArray[i_hk][j_hk])
		}
		printf("\n");
	}

	for (i_hk = (num_rows_hk -1); i_hk >= 0; i_hk--)
	{
		if (ptr_iArray[i_hk])
		{
			free(ptr_iArray[i_hk]);
			ptr_iArray[i_hk] = NULL;
			printf("Memory allocation to row %d has been successfully freed!", i_hk);
		}
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}