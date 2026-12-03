#include<stdio.h>

//defining struct
struct MyData
{
	int i_hk;
	float f_hk;
	double d_hk;
};

int main(void)
{
	//variable declaration
	struct MyData data;

	int i_size_hk;
	int f_size_hk;
	int d_size_hk;
	int struct_MyData_size_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//assigning data values to data members of struct
	data.i_hk = 30;
	data.f_hk = 11.45f;
	data.d_hk = 1.2995;

	//displaying values of data members of struct
	printf("Data members of struct MyData are: \n");
	printf("i = %d\n", data.i_hk);
	printf("f = %f\n", data.f_hk);
	printf("d = %lf\n", data.d_hk);

	//calculating sizes of data members
	i_size_hk = sizeof(data.i_hk);
	f_size_hk = sizeof(data.f_hk);
	d_size_hk = sizeof(data.d_hk);

	//displaying sizes
	printf("\n\n");
	printf("Sizes of Data members of struct MyData are: \n");
	printf("Size of i = %d\n", i_size_hk);
	printf("Size of f = %d\n", f_size_hk);
	printf("Size of d = %d\n", d_size_hk);

	//calculating sizeof entire struct MyData
	struct_MyData_size_hk = sizeof(struct MyData); //or sizeof(MyData)

	//displaying size of entire struct
	printf("\n\n");
	printf("Size of struct MyData : %d bytes\n\n", struct_MyData_size_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}