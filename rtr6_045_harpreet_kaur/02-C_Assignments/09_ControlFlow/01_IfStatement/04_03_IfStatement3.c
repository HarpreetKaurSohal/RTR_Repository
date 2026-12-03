#include<stdio.h>

int main(void)
{
	//variable declaration
	int num;

	//code 
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter value for num : ");
	scanf("%d", &num);

	if (num < 0)
	{
		printf("Num= %d is less than 0 (NEGATIVE)!\n", num);
	}
	if ((num > 0) && (num <= 100))
	{
		printf("Num= %d is between 0 and 100!\n", num);
	}
	if ((num > 100) && (num <= 200))
	{
		printf("Num= %d is between 100 and 200!\n", num);
	}
	if ((num > 200) && (num <= 300))
	{
		printf("Num= %d is between 200 and 300!\n", num);
	}
	if ((num > 300) && (num <= 400))
	{
		printf("Num= %d is between 300 and 400!\n", num);
	}
	if ((num > 400) && (num <= 500))
	{
		printf("Num= %d is between 400 and 500!\n", num);
	}
	if (num > 500)
	{
		printf("Num= %d is greater than 500!\n", num);
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}