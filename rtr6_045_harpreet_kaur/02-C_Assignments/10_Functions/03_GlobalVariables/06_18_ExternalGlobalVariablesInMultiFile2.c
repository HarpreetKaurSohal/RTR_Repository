#include<stdio.h>

void change_count_two(void)
{
	extern int global_count_hk;

	//code
	global_count_hk = global_count_hk + 1;
	printf("change_count_two(): Value of global count in File-2 = %d\n", global_count_hk);
}