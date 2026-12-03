#include<stdio.h>

//entry point function main() => valid return type and 3 parameters
int main(int argc, char *argv[],char *envp[])
{
	//variable declaration
	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Hello World!! \n"); //library function
	printf("Number of command line arguments = %d\n\n", argc);
	printf("Command line arguments passed to this program are- \n");
	for (i_hk = 0; i_hk < argc; i_hk++)
	{
		printf("Command line arguments number %d - %s\n", (i_hk + 1), argv[i_hk]);
	}

	printf("\n\n");
	printf("First 20 environmental variables passed to this program are: \n");
	for (i_hk = 0; i_hk < 20; i_hk++)
	{
		printf("Environment variable number %d - %s\n", (i_hk + 1), envp[i_hk]);
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}