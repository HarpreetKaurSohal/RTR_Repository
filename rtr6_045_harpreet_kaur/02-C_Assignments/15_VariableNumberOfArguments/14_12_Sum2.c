#include <stdio.h>
#include<stdarg.h>

int main(void)
{
	//function prototype
	int CalculateSum(int, ...);

	//variable declarations
	int answer;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	answer = CalculateSum(5, 10, 20, 30, 40, 50);
	printf("Answer = %d\n", answer);

	answer = CalculateSum(10, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1);
	printf("Answer = %d\n", answer);

	answer = CalculateSum(0);
	printf("Answer = %d\n", answer);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

int CalculateSum(int num, ...)
{
	//variable declaration
	int sum_total = 0;
	int n_hk;

	va_list numbers_list;

	//code
	va_start(numbers_list, num);

	while (num)
	{
		n_hk = va_arg(numbers_list, int);
		sum_total = sum_total + n_hk;
		num--;
	}

	va_end(numbers_list);
	return(sum_total);
}