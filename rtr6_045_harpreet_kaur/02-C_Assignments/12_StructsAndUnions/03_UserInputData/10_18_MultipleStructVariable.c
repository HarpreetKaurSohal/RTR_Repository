#include<stdio.h>

//defining struct
struct MyPoint
{
	int x_hk;
	int y_hk;
};

int main(void)
{
	//variable declaration
	struct MyPoint point_A_hk, point_B_hk, point_C_hk, point_D_hk, point_E_hk;

	//code 
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//user input data values to struct members
	printf("Enter X-coordinate for point 'A': ");
	scanf("%d", &point_A_hk.x_hk);
	printf("Enter Y-coordinate for point 'A': ");
	scanf("%d", &point_A_hk.y_hk);

	printf("Enter X-coordinate for point 'B': ");
	scanf("%d", &point_B_hk.x_hk);
	printf("Enter Y-coordinate for point 'B': ");
	scanf("%d", &point_B_hk.y_hk);

	printf("Enter X-coordinate for point 'C': ");
	scanf("%d", &point_C_hk.x_hk);
	printf("Enter Y-coordinate for point 'C': ");
	scanf("%d", &point_C_hk.y_hk);

	printf("Enter X-coordinate for point 'D': ");
	scanf("%d", &point_D_hk.x_hk);
	printf("Enter Y-coordinate for point 'D': ");
	scanf("%d", &point_D_hk.y_hk);

	printf("Enter X-coordinate for point 'E': ");
	scanf("%d", &point_E_hk.x_hk);
	printf("Enter Y-coordinate for point 'E': ");
	scanf("%d", &point_E_hk.y_hk);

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