#include<stdio.h>

#define NUM_EMPLOYEES 5

#define NAME_LENGTH 100
#define MARITAL_STATUS 10

struct Employee
{
	char name_hk[NAME_LENGTH];
	int age_hk;
	float salary_hk;
	char sex_hk;
	char marital_status_hk;
};

int main(void)
{
	//function prototype
	void MyGetString(char[], int);

	//variable declaration
	struct Employee EmployeeRecord[NUM_EMPLOYEES]; //array of 5 structs

	int i_hk;

	//code
	// printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//userInput initialization
	for (i_hk = 0; i_hk < NUM_EMPLOYEES; i_hk++)
	{
		printf("***************DATA ENTRY FOR EMPLOYEE NUMBER %d*************\n", (i_hk +1));
		printf("Enter Employee name : ");
		MyGetString(EmployeeRecord[i_hk].name_hk, NAME_LENGTH);

		printf("\n");
		printf("Enter Employee age(in years) : ");
		scanf("%d", &EmployeeRecord[i_hk].age_hk);

		printf("\n");
		printf("Enter Employee gender(M/m for male, F/f for female) : ");
		EmployeeRecord[i_hk].sex_hk = getch();
		printf("%c", EmployeeRecord[i_hk].sex_hk);
		EmployeeRecord[i_hk].sex_hk = toupper(EmployeeRecord[i_hk].sex_hk);

		printf("\n");
		printf("Enter Employee salary(in indian rupees) : ");
		scanf("%f", &EmployeeRecord[i_hk].salary_hk);

		printf("\n");
		printf("Is employee married ? (Y/y for Yes, N/n for No) : ");
		EmployeeRecord[i_hk].marital_status_hk = getch();
		printf("%c", EmployeeRecord[i_hk].marital_status_hk);
		EmployeeRecord[i_hk].marital_status_hk = toupper(EmployeeRecord[i_hk].marital_status_hk);

		printf("\n\n");
	}

	//display
	printf("****************DISPLAYING EMPLOYEE RECORD***************\n\n");
	for (i_hk = 0; i_hk < NUM_EMPLOYEES; i_hk++)
	{
		printf("***************EMPLOYEE NUMBER %d**************\n", (i_hk+1));
		printf("Name : %s\n", EmployeeRecord[i_hk].name_hk);
		printf("Age : %d years\n", EmployeeRecord[i_hk].age_hk);
		if (EmployeeRecord[i_hk].sex_hk == 'M' || EmployeeRecord[i_hk].sex_hk == 'm')
			printf("Gender : Male\n");
		else
			printf("Gender : Female\n");
		printf("Salary : Rs. %f\n", EmployeeRecord[i_hk].salary_hk);\
		if (EmployeeRecord[i_hk].marital_status_hk == 'Y' || EmployeeRecord[i_hk].marital_status_hk == 'y')
				printf("Marital status : Married\n");
		else
				printf("Marital status : Unmarried\n");
		printf("\n\n");
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void MyGetString(char str[], int str_size)
{
	//variable declaration
	int i_hk;
	char ch_hk = '\0';

	//code
	i_hk = 0;
	do 
	{
		ch_hk = getch();
		str[i_hk] = ch_hk;
		printf("%c", str[i_hk]);
		i_hk++;
	} while ((ch_hk != '\r') && (i_hk < str_size));

	if (i_hk == str_size)
		str[i_hk - 1] = '\0';
	else
		str[i_hk] = '\0';
}