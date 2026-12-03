#include<stdio.h>

struct MyNumber
{
	int num_hk;
	int num_table_hk[10];
};

struct NumTables
{
	struct MyNumber a_hk;
	struct MyNumber b_hk;
	struct MyNumber c_hk;
};

int main(void)
{
	//variable declaration
	struct NumTables tables_hk;
	int i_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	tables_hk.a_hk.num_hk = 2;
	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		tables_hk.a_hk.num_table_hk[i_hk] = tables_hk.a_hk.num_hk * (i_hk + 1);
	}
	printf("Table of %d : \n", tables_hk.a_hk.num_hk);
	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		printf("%d * %d = %d \n", tables_hk.a_hk.num_hk, (i_hk + 1), tables_hk.a_hk.num_table_hk[i_hk]);
	}

	tables_hk.b_hk.num_hk = 3;
	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		tables_hk.b_hk.num_table_hk[i_hk] = tables_hk.b_hk.num_hk * (i_hk + 1);
	}
	printf("Table of %d : \n", tables_hk.b_hk.num_hk);
	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		printf("%d * %d = %d \n", tables_hk.b_hk.num_hk, (i_hk + 1), tables_hk.b_hk.num_table_hk[i_hk]);
	}

	tables_hk.c_hk.num_hk = 4;
	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		tables_hk.c_hk.num_table_hk[i_hk] = tables_hk.c_hk.num_hk * (i_hk + 1);
	}
	printf("Table of %d : \n", tables_hk.c_hk.num_hk);
	for (i_hk = 0; i_hk < 10; i_hk++)
	{
		printf("%d * %d = %d \n", tables_hk.c_hk.num_hk, (i_hk + 1), tables_hk.c_hk.num_table_hk[i_hk]);
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}