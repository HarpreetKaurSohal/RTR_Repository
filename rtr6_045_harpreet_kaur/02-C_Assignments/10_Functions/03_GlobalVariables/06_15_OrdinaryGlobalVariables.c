#include<stdio.h>

//GLOBAL SCOPE
//if not initialized by us global variables are initialized to zero value by default
//but for good practice we shall explicitly initialized our global varaible with 0

int global_count_hk = 0;

int main(void)
{
	//function prototypes
	void change_count_one(void);
	void change_count_two(void);
	void change_count_three(void);

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("main() : Value of global_count = %d\n", global_count_hk);

	change_count_one();
	change_count_two();
	change_count_three();

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

//Global scope
void change_count_one(void)
{
	//code
	global_count_hk = 100;
	printf("change_count_one(): Value of global_count = %d\n", global_count_hk);
}

void change_count_two(void)
{
	//code
	global_count_hk = global_count_hk + 1;
	printf("change_count_two(): Value of global_count = %d\n", global_count_hk);
}

void change_count_three(void)
{
	//code
	global_count_hk = global_count_hk + 1;
	printf("change_count_three(): Value of global_count = %d\n", global_count_hk);
}