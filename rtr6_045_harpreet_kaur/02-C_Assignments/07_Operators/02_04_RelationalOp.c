#include<stdio.h>

int main(void)
{
	//variable declaration
	int HK_a;
	int HK_b;
	int HK_result;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter one integer:");
	scanf("%d", &HK_a);
	printf("\n");
	printf("Enter another integer:");
	scanf("%d", &HK_b);
	printf("\n\n");

	printf("If answer = 0, it is 'false'.\n");
	printf("If answer = 1, it is 'true'.\n\n");

	HK_result = (HK_a < HK_b);
	printf("(HK_a < HK_b) HK_a = %d is less than HK_b = %d \t Answer = %d\n", HK_a, HK_b, HK_result);

	HK_result = (HK_a > HK_b);
	printf("(HK_a > HK_b) HK_a = %d is greater than HK_b = %d \t Answer = %d\n", HK_a, HK_b, HK_result);

	HK_result = (HK_a <= HK_b);
	printf("(HK_a <= HK_b) HK_a = %d is less than or equal to HK_b = %d \t Answer = %d\n", HK_a, HK_b, HK_result);

	HK_result = (HK_a >= HK_b);
	printf("(HK_a >= HK_b) HK_a = %d is greater than or equal to HK_b = %d \t Answer = %d\n", HK_a, HK_b, HK_result);

	HK_result = (HK_a == HK_b);
	printf("(HK_a == HK_b) HK_a = %d is equal to HK_b = %d \t Answer = %d\n", HK_a, HK_b, HK_result);

	HK_result = (HK_a != HK_b);
	printf("(HK_a != HK_b) HK_a = %d is not equal to HK_b = %d \t Answer = %d\n", HK_a, HK_b, HK_result);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");

	return(0);
}