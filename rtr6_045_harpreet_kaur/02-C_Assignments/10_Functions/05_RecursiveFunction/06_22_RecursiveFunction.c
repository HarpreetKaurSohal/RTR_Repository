#include<stdio.h>

int main(int argc, char *argv[], char *envp[])
{
	//variable declaration
	unsigned int num_hk;

	//function prototype
	void recursive(unsigned int);

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter any number- \n");
	scanf("%u", &num_hk);

	printf("\n\n");
	printf("Output of Recursive function : \n");

	recursive(num_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void recursive(unsigned int n_hk)
{
	//code
	printf("n_hk = %d\n", n_hk);

	if (n_hk > 0)
	{
		recursive(n_hk - 1);
	}
}