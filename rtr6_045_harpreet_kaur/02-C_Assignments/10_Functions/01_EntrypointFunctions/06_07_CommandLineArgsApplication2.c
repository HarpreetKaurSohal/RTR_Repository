#include<stdio.h> //declaration of printf()
#include<stdlib.h> //declaration of exit()

int main(int argc, char* argv[], char* envp[])
{
	//variable declaration
	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	if (argc != 4) //Program name + first name + middle name + surname = 4 command line arguments are required
	{
		printf("\n\n");
		printf("Invalid usage! Exitting Now..\n\n");
		printf("Usage: CommandLineArgumentsApplication <first name> <middle name> <surname> ...\n\n");
		exit(0);
	}

	//This program prints your full name as entered in command line arguments
	printf("\n\n");
	printf("Your full name is : \n\n");
	for (i_hk = 1; i_hk < argc; i_hk++) //loop starts from 1 because argv[0] will return name of the program itself.
	{
		printf("%s", argv[i_hk]);
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}