#include<stdio.h>

struct Employee
{
	char name[100];
	int age;
	float salary;
	char sex;
	char marital_status;
};

int main(void)
{
	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("SIZES OF DATA TYPES AND POINTERS TO THOSE RESPECTIVE DATA TYPES: \n");
	printf("Size of int : %zd \t\t\t Size of pointer to int (*int) : %zd \t\t\t Size of pointer to pointer : %zd\n", sizeof(int), sizeof(int*), sizeof(int**));
	printf("Size of float : %zd \t\t\t Size of pointer to float (*float) : %zd \t\t\t Size of pointer to pointer : %zd\n", sizeof(float), sizeof(float*), sizeof(float**));
	printf("Size of double : %zd \t\t\t Size of pointer to double (*double) : %zd \t\t\t Size of pointer to pointer : %zd\n", sizeof(double), sizeof(double*), sizeof(double**));
	printf("Size of char : %zd \t\t\t Size of pointer to char (*char) : %zd \t\t\t Size of pointer to pointer : %zd\n", sizeof(char), sizeof(char*), sizeof(char**));
	printf("Size of struct Employee : %zd \t\t\t Size of pointer to struct Employee (struct Employee*) : %zd \t\t\t Size of pointer to pointer : %zd\n", sizeof(struct Employee), sizeof(struct Employee*), sizeof(struct Employee**));

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}