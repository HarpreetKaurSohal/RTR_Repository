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

	//Row1
	printf("***********Row1***********\n");
	printf("***********Column1***********\n");
	printf("iArray_hk[0][0][0] = %d\n", iArray_hk[0][0][0]);
	printf("iArray_hk[0][0][1] = %d\n", iArray_hk[0][0][1]);

	printf("***********Column2***********\n");
	printf("iArray_hk[0][1][0] = %d\n", iArray_hk[0][1][0]);
	printf("iArray_hk[0][1][1] = %d\n", iArray_hk[0][1][1]);

	printf("***********Column3***********\n");
	printf("iArray_hk[0][2][0] = %d\n", iArray_hk[0][2][0]);
	printf("iArray_hk[0][2][1] = %d\n", iArray_hk[0][2][1]);
	printf("\n\n");

	//Row2
	printf("***********Row2***********\n");
	printf("***********Column1***********\n");
	printf("iArray_hk[1][0][0] = %d\n", iArray_hk[1][0][0]);
	printf("iArray_hk[1][0][1] = %d\n", iArray_hk[1][0][1]);

	printf("***********Column2***********\n");
	printf("iArray_hk[1][1][0] = %d\n", iArray_hk[1][1][0]);
	printf("iArray_hk[1][1][1] = %d\n", iArray_hk[1][1][1]);

	printf("***********Column3***********\n");
	printf("iArray_hk[1][2][0] = %d\n", iArray_hk[1][2][0]);
	printf("iArray_hk[1][2][1] = %d\n", iArray_hk[1][2][1]);
	printf("\n\n");

	//Row3
	printf("***********Row3***********\n");
	printf("***********Column1***********\n");
	printf("iArray_hk[2][0][0] = %d\n", iArray_hk[2][0][0]);
	printf("iArray_hk[2][0][1] = %d\n", iArray_hk[2][0][1]);

	printf("***********Column2***********\n");
	printf("iArray_hk[2][1][0] = %d\n", iArray_hk[2][1][0]);
	printf("iArray_hk[2][1][1] = %d\n", iArray_hk[2][1][1]);

	printf("***********Column3***********\n");
	printf("iArray_hk[2][2][0] = %d\n", iArray_hk[2][2][0]);
	printf("iArray_hk[2][2][1] = %d\n", iArray_hk[2][2][1]);
	printf("\n\n");

	//Row4
	printf("***********Row4***********\n");
	printf("***********Column1***********\n");
	printf("iArray_hk[3][0][0] = %d\n", iArray_hk[3][0][0]);
	printf("iArray_hk[3][0][1] = %d\n", iArray_hk[3][0][1]);

	printf("***********Column2***********\n");
	printf("iArray_hk[3][1][0] = %d\n", iArray_hk[3][1][0]);
	printf("iArray_hk[3][1][1] = %d\n", iArray_hk[3][1][1]);

	printf("***********Column3***********\n");
	printf("iArray_hk[3][2][0] = %d\n", iArray_hk[3][2][0]);
	printf("iArray_hk[3][2][1] = %d\n", iArray_hk[3][2][1]);
	printf("\n\n");

	//Row5
	printf("***********Row5***********\n");
	printf("***********Column1***********\n");
	printf("iArray_hk[4][0][0] = %d\n", iArray_hk[4][0][0]);
	printf("iArray_hk[4][0][1] = %d\n", iArray_hk[4][0][1]);

	printf("***********Column2***********\n");
	printf("iArray_hk[4][1][0] = %d\n", iArray_hk[4][1][0]);
	printf("iArray_hk[4][1][1] = %d\n", iArray_hk[4][1][1]);

	printf("***********Column3***********\n");
	printf("iArray_hk[4][2][0] = %d\n", iArray_hk[4][2][0]);
	printf("iArray_hk[4][2][1] = %d\n", iArray_hk[4][2][1]);
	printf("\n\n");


	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}