#include<stdio.h>

int main(void)
{
	//variable declaration
	int iArray_hk[5][3][2] = { {{9,18}, {27,36}, {45,54}}, {{8,16}, {24,32}, {40,48}}, {{7,14}, {21,27}, {35,42}}, {{6,12}, {18,24}, {30,36}}, {{5,10}, {15,20}, {25,30}} };
	int int_size_hk, iArray_size_hk;
	int iArray_num_elements_hk, iArray_num_rows_hk, iArray_num_columns_hk, iArray_num_depth_hk;
	int i_hk, j_hk, k_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	int_size_hk = sizeof(int);

	iArray_size_hk = sizeof(iArray_hk);
	printf("Size of 3D integer array is = %d\n\n", iArray_size_hk);

	iArray_num_rows_hk = iArray_size_hk / sizeof(iArray_hk[0]);
	printf("Number of rows in 3D integer array is = %d\n\n", iArray_num_rows_hk);

	iArray_num_columns_hk = sizeof(iArray_hk[0]) / sizeof(iArray_hk[0][0]);
	printf("Number of columns in 3D integer array is = %d\n\n", iArray_num_columns_hk);

	iArray_num_depth_hk = sizeof(iArray_hk[0][0]) / int_size_hk;
	printf("Number of depth items in 3D integer array is = %d\n\n", iArray_num_depth_hk);

	iArray_num_elements_hk = iArray_num_rows_hk * iArray_num_columns_hk * iArray_num_depth_hk;
	printf("Number of elements in 3D integer array is = %d\n\n", iArray_num_elements_hk);

	printf("\n\n");
	printf("Elements in the 3D Array are: \n");

	for (i_hk = 0; i_hk < iArray_num_rows_hk; i_hk++)
	{
		printf("********************Row %d*********************\n", (i_hk + 1));
		for (j_hk = 0; j_hk < iArray_num_columns_hk; j_hk++)
		{
			printf("********************Column %d*********************\n", (j_hk + 1));
			for (k_hk = 0; k_hk < iArray_num_depth_hk; k_hk++)
			{
				printf("iArray_hk[%d][%d][%d] : %d\n", i_hk, j_hk, k_hk, iArray_hk[i_hk][j_hk][k_hk]);
			}
			printf("\n");
		}
		printf("\n\n");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}