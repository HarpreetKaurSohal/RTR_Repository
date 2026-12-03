#include<stdio.h> //declaration of printf()
#include<ctype.h> //declaration of atoi()
#include<stdlib.h> //declaration of exit()

int main(int argc, char* argv[], char* envp[])
{
	//variable declaration
	int i_hk;
	int num_hk;
	int sum_hk = 0;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	if (argc == 1)
	{
		printf("\n\n");
		printf("No numbers given for addition! Exitting Now..\n\n");
		printf("Usage: CommandLineArgumentsApplication <first number> <second number> ...\n\n");
		exit(0);
	}

	//This program adds all command line argumnets given in integer form only and outputs the sum.
	//With usage of atoi() all command line arguments other than 'int' are ignored

	printf("\n\n");
	printf("Sum of all integer command line arguments is : \n\n");
	for (i_hk = 1; i_hk < argc; i_hk++) //loop starts from 1 because argv[0] will return name of the program itself.
	{
		num_hk = atoi(argv[i_hk]);
		sum_hk = sum_hk + num_hk;
	}

	printf("Sum = %d\n\n", sum_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}