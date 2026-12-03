#include<stdio.h>

#define NAME_LENGTH 100
#define MARITAL_STATUS 10

struct Employee
{
	char name_hk[NAME_LENGTH];
	int age_hk;
	float salary_hk;
	char sex_hk;
	char marital_status_hk[MARITAL_STATUS];
};

int main(void)
{
	//variable declaration
	struct Employee EmployeeRecord[5]; //array of 5 structs

	char employee_rajesh[] = "Rajesh";
	char employee_sameer[] = "Sameer";
	char employee_kalyani[] = "Kalyani";
	char employee_sonali[] = "Sonali";
	char employee_shantanu[] = "Shantanu";

	int i_hk;

	//code
	// printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//hard coded initialization
	//employee1
	strcpy(EmployeeRecord[0].name_hk, employee_rajesh);
	EmployeeRecord[0].age_hk = 30;
	EmployeeRecord[0].sex_hk = 'M';
	EmployeeRecord[0].salary_hk = 50000.0f;
	strcpy(EmployeeRecord[0].marital_status_hk, "Unmarried");

	//employee2
	strcpy(EmployeeRecord[1].name_hk, employee_sameer);
	EmployeeRecord[1].age_hk = 32;
	EmployeeRecord[1].sex_hk = 'M';
	EmployeeRecord[1].salary_hk = 60000.0f;
	strcpy(EmployeeRecord[1].marital_status_hk, "Married");

	//employee3
	strcpy(EmployeeRecord[2].name_hk, employee_kalyani);
	EmployeeRecord[2].age_hk = 29;
	EmployeeRecord[2].sex_hk = 'F';
	EmployeeRecord[2].salary_hk = 62000.0f;
	strcpy(EmployeeRecord[2].marital_status_hk, "Unmarried");

	//employee4
	strcpy(EmployeeRecord[3].name_hk, employee_sonali);
	EmployeeRecord[3].age_hk = 33;
	EmployeeRecord[3].sex_hk = 'F';
	EmployeeRecord[3].salary_hk = 50000.0f;
	strcpy(EmployeeRecord[3].marital_status_hk, "Married");

	//employee5
	strcpy(EmployeeRecord[4].name_hk, employee_shantanu);
	EmployeeRecord[4].age_hk = 35;
	EmployeeRecord[4].sex_hk = 'M';
	EmployeeRecord[4].salary_hk = 55000.0f;
	strcpy(EmployeeRecord[4].marital_status_hk, "Married");

	//display
	printf("****************DISPLAYING EMPLOYEE RECORD***************\n\n");
	for (i_hk = 0; i_hk < 5; i_hk++)
	{
		printf("***************EMPLOYEE NUMBER %d**************\n", (i_hk+1));
		printf("Name : %s\n", EmployeeRecord[i_hk].name_hk);
		printf("Age : %d years\n", EmployeeRecord[i_hk].age_hk);
		if(EmployeeRecord[i_hk].sex_hk == 'M' || EmployeeRecord[i_hk].sex_hk == 'm')
			printf("Gender : Male\n");
		else 
			printf("Gender : Female\n");
		printf("Salary : Rs. %f\n", EmployeeRecord[i_hk].salary_hk);
		printf("Marital status : %s\n", EmployeeRecord[i_hk].marital_status_hk);
		printf("\n\n");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}