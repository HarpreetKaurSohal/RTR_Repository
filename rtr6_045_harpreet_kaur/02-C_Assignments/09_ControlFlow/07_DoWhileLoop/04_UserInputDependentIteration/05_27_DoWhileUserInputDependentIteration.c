#include<stdio.h>

int main(void)
{
	//variable declaration
	int i_num_hk, num_hk, i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter an integer value from which iteration must begin:");
	scanf("%d", &i_num_hk);

	printf("How many digits do you want to print from %d onwards?", i_num_hk);
	scanf("%d", &num_hk);

	printf("Printing digits %d to %d:\n", i_num_hk, (i_num_hk + num_hk));

	i_hk = i_num_hk;
	do
	{
		printf("\t%d\n", i_hk);
		i_hk++;
	} while (i_hk <= (i_num_hk + num_hk));

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}