#include<stdio.h>

#define MAX_NAME_LENGTH 100

struct Employee
{
	char name_hk[MAX_NAME_LENGTH];
	unsigned int age_hk;
	char gender_hk;
	double salary_hk;
};

struct MyData
{
	int i_hk;
	float f_hk;
	double d_hk;
	char c_hk;
};

int main(void)
{
	//typedefs
	typedef struct Employee MY_EMPLOYEE_TYPE;
	typedef struct MyData MY_DATA_TYPE;

	//variable declaration
	struct Employee emp_hk = { "Funny", 25, 'M', 10000.00 };
	MY_EMPLOYEE_TYPE emp_typedef = { "Bunny", 23, 'F', 20400.00 };

	struct MyData md_hk = { 30, 11.45f, 26.122017, 'X' };
	MY_DATA_TYPE md_typedef;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	md_typedef.i_hk = 9;
	md_typedef.f_hk = 1.5f;
	md_typedef.d_hk = 8.0326528;
	md_typedef.c_hk = 'P';

	printf("struct Employee : \n");
	printf("emp_hk.name_hk = %s\n", emp_hk.name_hk);
	printf("emp_hk.age_hk = %d\n", emp_hk.age_hk);
	printf("emp_hk.gender_hk = %c\n", emp_hk.gender_hk);
	printf("emp_hk.salary_hk = %lf\n", emp_hk.salary_hk);

	printf("\n\n");
	printf("My_Employee_Type : \n");
	printf("emp_typedef.typedef_hk = %s\n", emp_typedef.name_hk);
	printf("emp_typedef.age_hk = %d\n", emp_typedef.age_hk);
	printf("emp_typedef.gender_hk = %c\n", emp_typedef.gender_hk);
	printf("emp_typedef.salary_hk = %lf\n\n", emp_typedef.salary_hk);

	printf("struct MyData : \n");
	printf("md_hk.i_hk = %d\n", md_hk.i_hk);
	printf("md_hk.f_hk = %f\n", md_hk.f_hk);
	printf("md_hk.d_hk = %lf\n", md_hk.d_hk);
	printf("md_hk.c_hk = %c\n", md_hk.c_hk);

	printf("\n\n");
	printf("My_DATA_Type : \n\n");
	printf("md_typedef.i_hk = %d\n", md_typedef.i_hk);
	printf("md_typedef.f_hk = %f\n", md_typedef.f_hk);
	printf("md_typedef.d_hk = %lf\n", md_typedef.d_hk);
	printf("md_typedef.c_hk = %c\n", md_typedef.c_hk);


	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}