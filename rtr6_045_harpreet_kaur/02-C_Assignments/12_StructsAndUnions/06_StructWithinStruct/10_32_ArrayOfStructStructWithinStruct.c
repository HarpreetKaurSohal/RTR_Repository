#include<stdio.h>

struct MyNumber
{
	int num;
	int num_table[10];
};

struct NumTables
{
	struct MyNumber n;
};

int main(void)
{
	//variable decalaration
	struct NumTables tables[10];
	int i_hk, j_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		tables[i_hk].n.num = (i_hk + 1);
	}

	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		printf("Table of %d : \n", tables[i_hk].n.num);
		for (j_hk = 0; j_hk < 10; j_hk++)
		{
			tables[i_hk].n.num_table[j_hk] = tables[i_hk].n.num * (j_hk + 1);
			printf("%d * %d = %d\n", tables[i_hk].n.num, (j_hk + 1), tables[i_hk].n.num_table[j_hk]);
		}
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}