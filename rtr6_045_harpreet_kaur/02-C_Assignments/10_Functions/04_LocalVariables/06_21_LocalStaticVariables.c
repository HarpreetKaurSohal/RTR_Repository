#include<stdio.h>

int main(void)
{
	//variable declaration
	int a_hk = 5;

	//function prototype
	void change_count(void);

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("A_hk = %d\n\n", a_hk);

	change_count();
	change_count();
	change_count();

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
	//Local scope of main ends here
}

void change_count(void)
{
	//variable declaration
	static int local_count_hk = 0;

	//code
	local_count_hk = local_count_hk + 1;
	printf("Local count = %d\n", local_count_hk);
}