#include<stdio.h>

int main(void)
{
	//function declarations
	int AddIntegers(int, int);
	int SubtractIntegers(int, int);
	float AddFloats(float, float);

	//variable declarations
	typedef int (*AddIntsFnPtr)(int, int);
	AddIntsFnPtr ptrAddTwoIntegers = NULL;
	AddIntsFnPtr ptrFunc = NULL;

	typedef float (*AddFloatsFnPtr)(float, float);
	AddFloatsFnPtr ptrAddTwoFloats = NULL;

	int iAnswer_hk = 0;
	float fAnswer_hk = 0.0f;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	ptrAddTwoIntegers = AddIntegers;
	iAnswer_hk = ptrAddTwoIntegers(9, 30);
	printf("Sum of integers = %d \n\n", iAnswer_hk);

	ptrFunc = SubtractIntegers;
	iAnswer_hk = ptrFunc(9, 30);
	printf("Subtraction of integers = %d \n\n", iAnswer_hk);

	ptrAddTwoFloats = AddFloats;
	fAnswer_hk = ptrAddTwoFloats(11.45f, 8.2f);
	printf("Sum of floating point numbers = %f\n\n", fAnswer_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

int AddIntegers(int a, int b)
{
	//variable declaration
	int c_hk;

	//code
	c_hk = a + b;
	return c_hk;
}

int SubtractIntegers(int a, int b)
{
	//variable declaration
	int c_hk;

	//code
	if (a > b)
		c_hk = a - b;
	else
		c_hk = b - a;

	return(c_hk);
}

float AddFloats(float f_num1, float f_num2)
{
	//variable declarations
	float ans;

	//code
	ans = f_num1 + f_num2;
	return (ans);
}
