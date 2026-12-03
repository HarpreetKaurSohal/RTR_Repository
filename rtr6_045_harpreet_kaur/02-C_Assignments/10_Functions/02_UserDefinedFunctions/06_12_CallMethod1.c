#include<stdio.h>

int main(int argc, char* argv[], char* envp[])
{
	//function prototype
	void MyAddition(void);
	int MySubtraction(void);
	void MyMultiplication(int, int);
	int MyDivision(int, int);

	//variable declaration
	int res_subtract_hk;
	int a_multiply_hk, b_multiply_hk;
	int a_divide_hk, b_divide_hk, res_divide_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//Addition
	MyAddition();

	//Subtraction
	res_subtract_hk = MySubtraction();
	printf("\n\n");
	printf("Subtraction yields result = %d\n", res_subtract_hk);

	//Multiplication
	printf("\n\n");
	printf("Enter integer value for a_hk for multiplication : ");
	scanf("%d", &a_multiply_hk);

	printf("Enter integer value for b_hk for multiplication : ");
	scanf("%d", &b_multiply_hk);

	MyMultiplication(a_multiply_hk, b_multiply_hk);

	//Division
	printf("\n\n");
	printf("Enter integer value for a_hk for division : ");
	scanf("%d", &a_divide_hk);

	printf("Enter integer value for b_hk for division : ");
	scanf("%d", &b_divide_hk);

	res_divide_hk = MyDivision(a_divide_hk, b_divide_hk);

	printf("\n\n");
	printf("Division of a_hk = %d and b_hk = %d is %d", a_divide_hk, b_divide_hk, res_divide_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

//Function definition of MyAddition()
void MyAddition(void)
{
	//variable declaration
	int a_hk, b_hk, result_hk;

	//code
	printf("Enter integer value for a_hk for addition : ");
	scanf("%d", &a_hk);

	printf("Enter integer value for b_hk for addition : ");
	scanf("%d", &b_hk);

	result_hk = a_hk + b_hk;

	printf("\n\n");
	printf("Addition of a_hk = %d and b_hk = %d is %d", a_hk, b_hk, result_hk);
	printf("\n\n");
}

//Function definition of MySubtraction()
int MySubtraction(void)
{
	//variable declaration
	int a_hk, b_hk, result_hk;

	//code
	printf("Enter integer value for a_hk for subtraction : ");
	scanf("%d", &a_hk);

	printf("Enter integer value for b_hk for subtraction : ");
	scanf("%d", &b_hk);

	result_hk = a_hk - b_hk;

	return(result_hk);
}

//Function definition of MyMultiplication()
void MyMultiplication(int a_hk, int b_hk)
{
	//variable declaration
	int result_hk;

	//code
	result_hk = a_hk * b_hk;

	printf("\n\n");
	printf("Multiplication of a_hk = %d and b_hk = %d is %d", a_hk, b_hk, result_hk);
}

//Function definition of MyDivision()
int MyDivision(int a_hk, int b_hk)
{
	//variable declaration
	int result_hk;

	//code
	if(a_hk > b_hk)
		result_hk = a_hk / b_hk;
	else 
		result_hk = b_hk / a_hk;

	return(result_hk);
}