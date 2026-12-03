#include<stdio.h>

int main(int argc, char* argv[], char* envp[])
{
	//function prototype
	int MyAddition(void);

	//variable declaration: local variables to main
	int result_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	result_hk = MyAddition(); //function call

	printf("\n\n");
	printf("Sum = %d", result_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

//User defined function 
//Valid(int) return value, No parameters
int MyAddition(void) //function definition
{
	//variable declaration
	int a_hk, b_hk, sum_hk;

	//code
	printf("Enter integer value for a_hk : ");
	scanf("%d", &a_hk);

	printf("Enter integer value for b_hk : ");
	scanf("%d", &b_hk);

	sum_hk = a_hk + b_hk;

	return(sum_hk);
}