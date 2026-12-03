#include<stdio.h>

struct Employee
{
	char name_hk[10];
	int age_hk;
	float salary_hk;
	char sex_hk;
	char marital_status_hk;
};

int main(void)
{
	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Sizes of data types and pointers to those respective datatypes:  \n");
	printf("Size of int : %zd \t\t\t Size of pointer to int (int*) : %zd \n", sizeof(int), sizeof(int*));
	printf("Size of float : %zd \t\t\t Size of pointer to float (float*) : %zd \n", sizeof(float), sizeof(float*));
	printf("Size of double : %zd \t\t\t Size of pointer to double (double*) : %zd \n", sizeof(double), sizeof(double*));
	printf("Size of char : %zd \t\t\t Size of pointer to char (char*) : %zd \n", sizeof(char), sizeof(char*));
	printf("Size of struct Employee : %zd \t\t\t Size of pointer to struct Employee (struct Employee*) : %zd \n", sizeof(struct Employee), sizeof(struct Employee*));

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}