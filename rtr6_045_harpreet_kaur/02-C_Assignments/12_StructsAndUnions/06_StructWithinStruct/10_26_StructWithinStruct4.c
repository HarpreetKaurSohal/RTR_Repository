#include<stdio.h>

int main(void)
{
	//variable declaration
	int length_hk, breadth_hk, area_hk;

	//defining struct
	struct MyPoint
	{
		int x_hk;
		int y_hk;
	};

	struct Rectangle {
		struct MyPoint point1_hk, point2_hk;
	};

	struct Rectangle rect_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter leftmost X-coordinate of Rectangle : ");
	scanf("%d", &rect_hk.point1_hk.x_hk);

	printf("\n\n");
	printf("Enter bottommost Y-coordinate of Rectangle : ");
	scanf("%d", &rect_hk.point1_hk.y_hk);

	printf("\n\n");
	printf("Enter rightmost X-coordinate of Rectangle : ");
	scanf("%d", &rect_hk.point2_hk.x_hk);

	printf("\n\n");
	printf("Enter topmost Y-coordinate of Rectangle : ");
	scanf("%d", &rect_hk.point2_hk.y_hk);

	length_hk = rect_hk.point2_hk.y_hk - rect_hk.point1_hk.y_hk;
	if (length_hk < 0)
		length_hk = length_hk * -1;
	breadth_hk = rect_hk.point2_hk.x_hk - rect_hk.point1_hk.x_hk;
	if (breadth_hk < 0)
		breadth_hk = breadth_hk * -1;

	area_hk = length_hk * breadth_hk;

	printf("\n\n");
	printf("Length of the rectangle = %d\n", length_hk);
	printf("Breadth of the rectangle = %d\n", breadth_hk);
	printf("Area of the rectangle = %d\n", area_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}