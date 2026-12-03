#include<stdio.h>

//defining struct
struct MyPoint
{
	int x_hk;
	int y_hk;
};

struct MyPointProperties
{
	int quadrant_hk;
	char axis_location_hk[10];
};

int main(void)
{
	struct MyPoint point_hk;
	struct MyPointProperties point_properties;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter X-coordinate for point A: ");
	scanf("%d", &point_hk.x_hk);
	printf("Enter y-coordinate for point A: ");
	scanf("%d", &point_hk.y_hk);

	printf("Point coordinates (x,y) are : (%d, %d)\n\n", point_hk.x_hk, point_hk.y_hk);
	if (point_hk.x_hk == 0 && point_hk.y_hk == 0)
		printf("The point is the origin (%d,%d)\n", point_hk.x_hk, point_hk.y_hk);
	else
	{
		if (point_hk.x_hk == 0)
		{
			if (point_hk.y_hk < 0)
				strcpy(point_properties.axis_location_hk, "Negative Y");
			if (point_hk.y_hk > 0)
				strcpy(point_properties.axis_location_hk, "Positive Y");
			point_properties.quadrant_hk = 0;
			printf("The point lies on the %s axis!\n", point_properties.axis_location_hk);
		}
		else if (point_hk.y_hk == 0)
		{
			if (point_hk.x_hk < 0)
				strcpy(point_properties.axis_location_hk, "Negative X");
			if (point_hk.x_hk > 0)
				strcpy(point_properties.axis_location_hk, "Positive X");
			point_properties.quadrant_hk = 0;
			printf("The point lies on the %s axis!\n", point_properties.axis_location_hk);
		}
		else
		{
			point_properties.axis_location_hk[0] = '\0';
			if (point_hk.x_hk > 0 && point_hk.y_hk > 0)
				point_properties.quadrant_hk = 1;
			else if (point_hk.x_hk < 0 && point_hk.y_hk > 0)
				point_properties.quadrant_hk = 2;
			else if (point_hk.x_hk < 0 && point_hk.y_hk < 0)
				point_properties.quadrant_hk = 3;
			else
				point_properties.quadrant_hk = 4;
			printf("The point lies in quadrant number %d!\n", point_properties.quadrant_hk);
		}
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}