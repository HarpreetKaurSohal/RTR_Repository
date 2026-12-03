#include<stdio.h>

//GLOBAL SCOPE
//if not initialized by us global variables are initialized to zero value by default
//but for good practice we shall explicitly initialized our global varaible with 0

int main(void)
{
	//function prototypes
	void change_count(void);

	//variable declaration 
	extern int global_count_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Value of global_count before change_count() = %d\n", global_count_hk);
	change_count();
	printf("Value of global_count after change_count() = %d\n", global_count_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

//Global scope
int global_count_hk = 0;

void change_count(void)
{
	//code
	global_count_hk = 5;
	printf("change_count(): Value of global_count = %d\n", global_count_hk);
}