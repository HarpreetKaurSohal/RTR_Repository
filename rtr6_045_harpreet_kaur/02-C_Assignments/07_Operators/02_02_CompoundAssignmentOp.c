#include<stdio.h>

int main(void)
{
	//variable declaration
	int HK_a;
	int HK_b;
	int HK_x;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter a number:");
	scanf("%d", &HK_a);
	printf("\n");
	printf("Enter another number:");
	scanf("%d", &HK_b);
	printf("\n\n");

	HK_x = HK_a;
	HK_a += HK_b; //a = a+b
	printf("Addition of HK_a = %d and HK_b = %d gives %d.\n", HK_x, HK_b, HK_a);

	HK_x = HK_a;
	HK_a -= HK_b; //a = a-b
	printf("Subtraction of HK_a = %d and HK_b = %d gives %d.\n", HK_x, HK_b, HK_a);

	HK_x = HK_a;
	HK_a *= HK_b; //a = a*b
	printf("Multiplication of HK_a = %d and HK_b = %d gives %d.\n", HK_x, HK_b, HK_a);

	HK_x = HK_a;
	HK_a /= HK_b; //a = a/b
	printf("Division of HK_a = %d and HK_b = %d gives quotient %d.\n", HK_x, HK_b, HK_a);

	HK_x = HK_a;
	HK_a %= HK_b; //a = a%b
	printf("Division of HK_a = %d and HK_b = %d gives remainder %d.\n", HK_x, HK_b, HK_a);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
}