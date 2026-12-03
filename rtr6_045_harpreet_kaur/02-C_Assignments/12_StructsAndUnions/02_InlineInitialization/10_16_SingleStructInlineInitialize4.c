#include<stdio.h>

struct MyData
{
	int i_hk;
	float f_hk;
	double d_hk;
	char c_hk;
};

int main(void)
{
	//struct variable declaration
	struct MyData data_One_hk = { 9, 8.2f, 9.834726, 'H' };
	//K will be assigned to i of data_two but K is a char and i is an integer
	//so P is converted to decimal integer ascii value and 80 is assigned to i
	//6.2 will be assigned to f 
	//12.23... will be assigned to double
	//68 will be assigned to char but 68 is an integer and c is a char
	//so 68 is converted to decimal ascii value and its corresponding char is 'D'
	struct MyData data_Two_hk = { 'K', 6.2f, 12.239847, 68 };
	//36 will be assigned to int i
	//S will be assigned to f but s is char and f is a floating point value 
	//so s is converted to its integer ascii value and later converted to floating point value and stored
	struct MyData data_Three_hk = { 36, 'S'};
	struct MyData data_Four_hk = { 79 };

	//code
	//displaying values of the data members of struct 
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Data members of struct MyData data_one_hk are: \n");
	printf("i = %d\n", data_One_hk.i_hk);
	printf("f = %f\n", data_One_hk.f_hk);
	printf("d = %lf\n", data_One_hk.d_hk);
	printf("c = %c\n", data_One_hk.c_hk);

	printf("Data members of struct MyData data_two_hk are: \n");
	printf("i = %d\n", data_Two_hk.i_hk);
	printf("f = %f\n", data_Two_hk.f_hk);
	printf("d = %lf\n", data_Two_hk.d_hk);
	printf("c = %c\n", data_Two_hk.c_hk);

	printf("Data members of struct MyData data_three_hk are: \n");
	printf("i = %d\n", data_Three_hk.i_hk);
	printf("f = %f\n", data_Three_hk.f_hk);
	printf("d = %lf\n", data_Three_hk.d_hk);
	printf("c = %c\n", data_Three_hk.c_hk);

	printf("Data members of struct MyData data_four_hk are: \n");
	printf("i = %d\n", data_Four_hk.i_hk);
	printf("f = %f\n", data_Four_hk.f_hk);
	printf("d = %lf\n", data_Four_hk.d_hk);
	printf("c = %c\n", data_Four_hk.c_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}