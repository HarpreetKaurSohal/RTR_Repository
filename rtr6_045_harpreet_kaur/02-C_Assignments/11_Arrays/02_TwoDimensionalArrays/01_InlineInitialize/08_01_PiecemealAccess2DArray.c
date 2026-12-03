#include<stdio.h>

int main(void)
{
	//variable declaration
	int iArray_hk[5][3] = { {1,2,3}, {2,4,6}, {3,6,9}, {4,8,12}, {5,10,15} }; //inline initialize
	int int_size_hk;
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

	//Row1
	printf("***********Row1***********\n");
	printf("iArray_hk[0][0] = %d\n", iArray_hk[0][0]);
	printf("iArray_hk[0][1] = %d\n", iArray_hk[0][1]);
	printf("iArray_hk[0][2] = %d\n", iArray_hk[0][2]);

	//Row2
	printf("***********Row2***********\n");
	printf("iArray_hk[1][0] = %d\n", iArray_hk[1][0]);
	printf("iArray_hk[1][1] = %d\n", iArray_hk[1][1]);
	printf("iArray_hk[1][2] = %d\n", iArray_hk[1][2]);

	//Row3
	printf("***********Row3***********\n");
	printf("iArray_hk[2][0] = %d\n", iArray_hk[2][0]);
	printf("iArray_hk[2][1] = %d\n", iArray_hk[2][1]);
	printf("iArray_hk[2][2] = %d\n", iArray_hk[2][2]);

	//Row4
	printf("***********Row4***********\n");
	printf("iArray_hk[3][0] = %d\n", iArray_hk[3][0]);
	printf("iArray_hk[3][1] = %d\n", iArray_hk[3][1]);
	printf("iArray_hk[3][2] = %d\n", iArray_hk[3][2]);

	//Row5
	printf("***********Row5***********\n");
	printf("iArray_hk[4][0] = %d\n", iArray_hk[4][0]);
	printf("iArray_hk[4][1] = %d\n", iArray_hk[4][1]);
	printf("iArray_hk[4][2] = %d\n", iArray_hk[4][2]);


	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}