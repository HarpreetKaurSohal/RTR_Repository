#include<stdio.h>

//defining struct
struct MyPoint
{
	int x_hk;
	int y_hk;
};

int main(void)
{
	struct MyPoint point_A_hk, point_B_hk, point_C_hk, point_D_hk, point_E_hk;

	//code 
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//assigning data values to struct members
	point_A_hk.x_hk = 3;
	point_A_hk.y_hk = 0;

	point_B_hk.x_hk = 1;
	point_B_hk.y_hk = 2;

	point_C_hk.x_hk = 9;
	point_C_hk.y_hk = 6;

	point_D_hk.x_hk = 8;
	point_D_hk.y_hk = 2;

	point_E_hk.x_hk = 11;
	point_E_hk.y_hk = 8;

	//displaying values of data members 
	printf("Coordinates (x,y) of point 'A' are - (%d, %d)\n\n", point_A_hk.x_hk, point_A_hk.y_hk);
	printf("Coordinates (x,y) of point 'B' are - (%d, %d)\n\n", point_B_hk.x_hk, point_B_hk.y_hk);
	printf("Coordinates (x,y) of point 'C' are - (%d, %d)\n\n", point_C_hk.x_hk, point_C_hk.y_hk);
	printf("Coordinates (x,y) of point 'D' are - (%d, %d)\n\n", point_D_hk.x_hk, point_D_hk.y_hk);
	printf("Coordinates (x,y) of point 'E' are - (%d, %d)\n\n", point_E_hk.x_hk, point_E_hk.y_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}