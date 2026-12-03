#include<stdio.h>

int main(void)
{
	//variable declaration
	int iArray_One_hk[5];
	int iArray_Two_hk[5][3];
	int iArray_Three_hk[100][100][5];

	int num_rows_2D_hk;
	int num_columns_2D_hk;
	int num_elements_2D_hk;

	int num_rows_3D_hk;
	int num_columns_3D_hk;
	int num_depth_3D_hk;
	int num_elements_3D_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//1D array
	printf("Size of 1D integer array is = %zu\n\n", sizeof(iArray_One_hk));
	printf("Number of elements in 1D integer array is = %zu\n\n", (sizeof(iArray_One_hk) / sizeof(int)));

	//2d array
	printf("Size of 2D integer array is = %zu\n\n", sizeof(iArray_Two_hk));

	num_rows_2D_hk = sizeof(iArray_Two_hk) / sizeof(iArray_Two_hk[0]);
	printf("Number of rows in 2D integer array is = %zu\n\n", sizeof(iArray_Two_hk) / sizeof(iArray_Two_hk[0]));

	num_columns_2D_hk = sizeof(iArray_Two_hk[0]) / sizeof(iArray_Two_hk[0][0]);
	printf("Number of columns in 2D integer array is = %zu\n\n", sizeof(iArray_Two_hk[0]) / sizeof(iArray_Two_hk[0][0]));

	num_elements_2D_hk = num_rows_2D_hk * num_columns_2D_hk ;
	printf("Number of elements in 2D integer array is = %d\n\n", num_elements_2D_hk);

	//3D array
	printf("Size of 3D integer array is = %zu\n\n", sizeof(iArray_Three_hk));

	num_rows_3D_hk = sizeof(iArray_Three_hk) / sizeof(iArray_Three_hk[0]);
	printf("Number of rows in 3D integer array is = %zu\n\n", sizeof(iArray_Three_hk) / sizeof(iArray_Three_hk[0]));

	num_columns_3D_hk = sizeof(iArray_Three_hk[0]) / sizeof(iArray_Three_hk[0][0]);
	printf("Number of columns in 3D integer array is = %zu\n\n", sizeof(iArray_Three_hk[0]) / sizeof(iArray_Three_hk[0][0]));

	num_depth_3D_hk = sizeof(iArray_Three_hk[0][0]) / sizeof(iArray_Three_hk[0][0][0]);
	printf("Number of depth items in 3D integer array is = %zu\n\n", sizeof(iArray_Three_hk[0][0]) / sizeof(iArray_Three_hk[0][0][0]));

	num_elements_3D_hk = num_rows_3D_hk * num_columns_3D_hk * num_depth_3D_hk;
	printf("Number of elements in 3D integer array is = %d\n\n", num_elements_3D_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);

}