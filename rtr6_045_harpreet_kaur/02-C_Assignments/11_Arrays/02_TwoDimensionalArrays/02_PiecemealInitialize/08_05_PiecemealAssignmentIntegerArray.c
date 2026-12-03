#include<stdio.h>

int main(void)
{
	//variable declaration
	int iArray_hk[3][5];
	int int_size_hk;
	int iArray_size_hk;
	int iArray_num_elements_hk, iArray_num_rows_hk, iArray_num_columns_hk;
	int i_hk, j_hk;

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
	printf("Elements in the 2D Array are: \n");

	//Row1
	iArray_hk[0][0] = 21;
	iArray_hk[0][1] = 42;
	iArray_hk[0][2] = 63;
	iArray_hk[0][3] = 84;
	iArray_hk[0][4] = 105;

	//Row2
	iArray_hk[1][0] = 22;
	iArray_hk[1][1] = 44;
	iArray_hk[1][2] = 66;
	iArray_hk[1][3] = 88;
	iArray_hk[1][4] = 110;

	//Row3
	iArray_hk[2][0] = 23;
	iArray_hk[2][1] = 46;
	iArray_hk[2][2] = 69;
	iArray_hk[2][3] = 92;
	iArray_hk[2][4] = 115;

	//display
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