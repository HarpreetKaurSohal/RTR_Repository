#include<stdio.h>

#define MAX_NUMBER(a, b) ((a > b) ? a : b)

int main(int argc, char* argv[], char* envp[])
{
	//variable declaration
	int iNum_01_hk;
	int iNum_02_hk;
	int iResult_hk;

	float fNum_01_hk;
	float fNum_02_hk;
	float fResult_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//Comparing integer values
	printf("Enter an integer number- ");
	scanf("%d", &iNum_01_hk);

	printf("\n\n");
	printf("Enter another integer number- ");
	scanf("%d", &iNum_02_hk);

	iResult_hk = MAX_NUMBER(iNum_01_hk, iNum_02_hk);
	printf("\n\n");
	printf("Result of macro function for integer numbers = %d\n", iResult_hk);

	//Comparing floating point values
	printf("Enter a floating point number- ");
	scanf("%f", &fNum_01_hk);

	printf("\n\n");
	printf("Enter another floating point number- ");
	scanf("%f", &fNum_02_hk);

	fResult_hk = MAX_NUMBER(fNum_01_hk, fNum_02_hk);
	printf("\n\n");
	printf("Result of macro function for floating point numbers = %f\n", fResult_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}