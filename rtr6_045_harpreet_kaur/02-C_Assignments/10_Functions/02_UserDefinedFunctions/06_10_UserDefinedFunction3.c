#include<stdio.h>

int main(int argc, char* argv[], char* envp[])
{
	//function prototype
	void MyAddition(int, int);

	//variable declaration: local variables to main
	int a_hk, b_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter integer value for a_hk : ");
	scanf("%d", &a_hk);

	printf("Enter integer value for b_hk : ");
	scanf("%d", &b_hk);

	MyAddition(a_hk, b_hk); //function call

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

//User defined function 
//No return value, Valid parameters
void MyAddition(int a_hk, int b_hk) //function definition
{
	//variable declaration
	int sum_hk;

	//code
	sum_hk = a_hk + b_hk;
	printf("\n\n");
	printf("Sum of a_hk = %d and b_hk = %d is %d", a_hk, b_hk, sum_hk);

}