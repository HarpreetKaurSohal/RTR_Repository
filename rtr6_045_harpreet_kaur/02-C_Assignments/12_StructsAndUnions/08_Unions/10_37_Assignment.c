#include<stdio.h>

union MyUnion
{
	int i_hk;
	float f_hk;
	double d_hk;
	char c_hk;
};

int main(void)
{
	//variable declaration
	union MyUnion u1_hk, u2_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Members of union u1 are: \n");

	u1_hk.i_hk = 9;
	u1_hk.f_hk = 8.7f;
	u1_hk.d_hk = 1.234567;
	u1_hk.c_hk = 'p';

	printf("u1_hk.i_hk = %d\n", u1_hk.i_hk);
	printf("u1_hk.f_hk = %f\n", u1_hk.f_hk);
	printf("u1_hk.d_hk = %lf\n", u1_hk.d_hk);
	printf("u1_hk.c_hk = %c\n\n", u1_hk.c_hk);

	printf("Addresses of members of struct are: \n");
	printf("u1_hk.i_hk = %p\n", &u1_hk.i_hk);
	printf("u1_hk.f_hk = %p\n", &u1_hk.f_hk);
	printf("u1_hk.d_hk = %p\n", &u1_hk.d_hk);
	printf("u1_hk.c_hk = %p\n\n", &u1_hk.c_hk);

	printf("MyUnion u1_hk = %p\n\n", &u1_hk);

	printf("Members of union u2 are: \n");

	u2_hk.i_hk = 3;
	printf("u2_hk.i_hk = %d\n", u2_hk.i_hk);

	u2_hk.f_hk = 4.5f;
	printf("u2_hk.f_hk = %f\n", u2_hk.f_hk);

	u2_hk.d_hk = 5.12764;
	printf("u2_hk.d_hk = %lf\n", u2_hk.d_hk);

	u2_hk.c_hk = 'A';
	printf("u2_hk.c_hk = %c\n\n", u2_hk.c_hk);

	printf("Addresses of members of struct are: \n");
	printf("u2_hk.i_hk = %p\n", &u2_hk.i_hk);
	printf("u2_hk.f_hk = %p\n", &u2_hk.f_hk);
	printf("u2_hk.d_hk = %p\n", &u2_hk.d_hk);
	printf("u2_hk.c_hk = %p\n\n", &u2_hk.c_hk);

	printf("MyUnion u2_hk = %p\n\n", &u2_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}