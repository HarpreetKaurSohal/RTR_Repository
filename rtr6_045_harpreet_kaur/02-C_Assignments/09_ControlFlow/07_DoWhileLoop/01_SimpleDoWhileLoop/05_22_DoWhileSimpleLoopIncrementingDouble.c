#include<stdio.h>

int main(void)
{
	//variable declaration
	int i_hk, j_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Printing digits 1 to 10 and 10 to 100: \n\n");

	i_hk = 1;
	j_hk = 10;
	do
	{
		printf("\t%d \t%d\n", i_hk, j_hk);
		i_hk++;
		j_hk = j_hk + 10;
	} while (i_hk <= 10, j_hk <= 100);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");

	return(0);
}