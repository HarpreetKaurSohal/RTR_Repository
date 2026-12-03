#include<stdio.h>

int main(void)
{
	//variable declaration
	int iArray_hk[5][3] = { {1,2,3}, {2,4,6}, {3,6,9}, {4,8,12}, {5,10,15} }; //inline initialize
	int int_size_hk, i_hk, j_hk;
	int iArray_size_hk;
	int iArray_num_elements_hk, iArray_num_rows_hk, iArray_num_columns_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	int_size_hk = sizeof(int);

	iArray_size_hk = sizeof(iArray_hk);
	printf("Size of 2D integer array is = %d\n\n", iArray_size_hk);

	iArray_num_rows_hk = iArray_size_hk / sizeof(iArray_hk[0]);
	printf("Number of rows in 2D integer array is = %d\n\n", iArray_num_rows_hk);

	iArray_num_columns_hk = sizeof(iArray_hk[0]) / int_size_hk;
	printf("Number of columns in 2D integer array is = %d\n\n", iArray_num_columns_hk);

	iArray_num_elements_hk = iArray_num_rows_hk * iArray_num_columns_hk;
	printf("Number of elements in 2D integer array is = %d\n\n", iArray_num_elements_hk);

	printf("\n\n");
	printf("Elements in the 2D Arry are: \n");

	for (i_hk = 0; i_hk < iArray_num_rows_hk; i_hk++)
	{
		printf("***********Row %d***********\n", (i_hk + 1));
		for (j_hk = 0; j_hk < iArray_num_columns_hk; j_hk++)
		{
			printf("iArray_hk[%d][%d] = %d\n", i_hk, j_hk, iArray_hk[i_hk][j_hk]);
		}
		printf("\n\n");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}