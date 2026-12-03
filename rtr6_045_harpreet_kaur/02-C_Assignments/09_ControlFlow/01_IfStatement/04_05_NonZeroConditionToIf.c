#include<stdio.h>

int main(void)
{
	//variable declaration
	int a;

	//code 
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	a = 5;
	if (a)//non-zero positive value
	{
		printf("if-block 1: 'A' Exists and has value = %d\n\n", a);
	}

	a = -5;
	if (a)//non-zero negative value
	{
		printf("if-block 2: 'A' Exists and has value = %d\n\n", a);
	}

	a = 0;
	if (a)//zero value
	{
		printf("if-block 3: 'A' Exists and has value = %d\n\n", a);
	}

	printf("All three if statements are done!!\n");

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}