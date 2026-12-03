#include<stdio.h>

int main(void) 
{
	//variable declaration
	int age;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter your age : ");
	scanf("%d", &age);

	if (age >= 18)
	{
		printf("You are eligible for voting!\n");
	}
	printf("You are NOT eligible for voting!\n");

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}