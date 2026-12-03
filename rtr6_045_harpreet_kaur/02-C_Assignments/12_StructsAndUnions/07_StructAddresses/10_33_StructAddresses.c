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
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//assigning data values to data members of struct
	data.i_hk = 30;
	data.f_hk = 11.45f;
	data.d_hk = 1.2995;
	data.c_hk = 'H';

	//displaying values of data members of struct
	printf("Data members of struct MyData are: \n");
	printf("i = %d\n", data.i_hk);
	printf("f = %f\n", data.f_hk);
	printf("d = %lf\n", data.d_hk);
	printf("c = %c\n\n", data.c_hk);
	
	//addresses
	printf("Addresses of Data members of struct MyData are: \n");
	printf("i occupies addresses from %p\n", &data.i_hk);
	printf("f occupies addresses from %p\n", &data.f_hk);
	printf("d occupies addresses from %p\n", &data.d_hk);
	printf("c occupies addresses from %p\n\n", &data.c_hk);

	printf("Starting address of struct MyData variable data is  = %p\n", &data);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}