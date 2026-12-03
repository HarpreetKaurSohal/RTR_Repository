#include<stdio.h>

int global_count_hk = 0;

int main(void)
{
	//function prototypes
	void change_count(void);
	void change_count_one(void);
	void change_count_two(void);

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	change_count();
	change_count_one();
	change_count_two();

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void change_count(void)
{
	//code
	global_count_hk = global_count_hk + 1;
	printf("change_count(): Value of global count in File-3 = %d\n", global_count_hk);
}