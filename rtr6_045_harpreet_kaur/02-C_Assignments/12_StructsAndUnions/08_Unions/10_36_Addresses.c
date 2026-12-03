#include<stdio.h>

struct MyStruct
{
	int i_hk;
	float f_hk;
	double d_hk;
	char c_hk;
};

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
	struct MyStruct s_hk;
	union MyUnion u_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Members of struct are: \n");

	s_hk.i_hk = 9;
	s_hk.f_hk = 8.7f;
	s_hk.d_hk = 1.234567;
	s_hk.c_hk = 'p';

	printf("s_hk.i_hk = %d\n", s_hk.i_hk);
	printf("s_hk.f_hk = %f\n", s_hk.f_hk);
	printf("s_hk.d_hk = %lf\n", s_hk.d_hk);
	printf("s_hk.c_hk = %c\n\n", s_hk.c_hk);

	printf("Addresses of members of struct are: \n");
	printf("s_hk.i_hk = %p\n", &s_hk.i_hk);
	printf("s_hk.f_hk = %p\n", &s_hk.f_hk);
	printf("s_hk.d_hk = %p\n", &s_hk.d_hk);
	printf("s_hk.c_hk = %p\n\n", &s_hk.c_hk);

	printf("MyStruct s_hk = %p\n\n", &s_hk);

	printf("Members of union are: \n");

	u_hk.i_hk = 3;
	printf("u_hk.i_hk = %d\n", u_hk.i_hk);

	u_hk.f_hk = 4.5f;
	printf("u_hk.f_hk = %f\n", u_hk.f_hk);

	u_hk.d_hk = 5.12764;
	printf("u_hk.d_hk = %lf\n", u_hk.d_hk);

	u_hk.c_hk = 'A';
	printf("u_hk.c_hk = %c\n\n", u_hk.c_hk);

	printf("Addresses of members of struct are: \n");
	printf("u_hk.i_hk = %p\n", &u_hk.i_hk);
	printf("u_hk.f_hk = %p\n", &u_hk.f_hk);
	printf("u_hk.d_hk = %p\n", &u_hk.d_hk);
	printf("u_hk.c_hk = %p\n\n", &u_hk.c_hk);

	printf("MyUnion u_hk = %p\n\n", &u_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}