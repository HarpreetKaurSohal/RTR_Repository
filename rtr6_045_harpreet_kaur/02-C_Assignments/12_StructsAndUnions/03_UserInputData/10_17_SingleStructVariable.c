#include<stdio.h>

//defining struct
struct MyData
{
	int i_hk;
	float f_hk;
	double d_hk;
	char c_hk;
};

int main(void)
{
	//variable declaration
	struct MyData data;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//user input data values to data members of struct
	printf("Enter integer value for data member 'i' of struct MyData : \n");
	scanf("%d", &data.i_hk);

	printf("Enter float value for data member 'f' of struct MyData : \n");
	scanf("%f", &data.f_hk);

	printf("Enter double value for data member 'd' of struct MyData : \n");
	scanf("%lf", &data.d_hk);

	printf("Enter char value for data member 'c' of struct MyData : \n");
	data.c_hk = getch();

	//displaying values of data members of struct
	printf("Data members of struct MyData are: \n");
	printf("i = %d\n", data.i_hk);
	printf("f = %f\n", data.f_hk);
	printf("d = %lf\n", data.d_hk);
	printf("c = %c\n", data.c_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}