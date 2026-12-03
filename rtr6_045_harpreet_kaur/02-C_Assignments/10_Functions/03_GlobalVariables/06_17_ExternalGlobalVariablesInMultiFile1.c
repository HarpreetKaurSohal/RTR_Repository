#include<stdio.h>

extern int global_count_hk;

void change_count_one(void)
{
	//code
	global_count_hk = global_count_hk + 1;
	printf("change_count_one(): Value of global count in File-1 = %d\n", global_count_hk);
}