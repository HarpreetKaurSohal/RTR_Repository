#include<stdio.h>

//calling only one functions in main rest of the function trace their call indirectly to main()
int main(int argc, char* argv[], char* envp[])
{
	//function prototype;
	void Function_Country(void);

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	Function_Country();

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void Function_Country(void)
{
	//function prototypes
	void Function_OfAMC(void);

	//code
	Function_OfAMC();
	printf("\n\n");
	printf("I live in India!");
}

void Function_OfAMC(void)
{
	//function prototypes
	void Function_Surname(void);

	//code
	Function_Surname();
	printf("\n\n");
	printf("Of ASTROMEDICOMP");
}

void Function_Surname(void)
{
	//function prototypes
	void Function_Middlename(void);

	//code
	Function_Middlename();
	printf("\n\n");
	printf("Sohal");
}

void Function_Middlename(void)
{
	//function prototypes
	void Function_FirstName(void);

	//code
	Function_FirstName();
	printf("\n\n");
	printf("Kaur");
}

void Function_FirstName(void)
{
	//function prototypes
	void Function_Is(void);

	//code
	Function_Is();
	printf("\n\n");
	printf("Harpreet");
}

void Function_Is(void)
{
	//function prototypes
	void Function_Name(void);

	//code
	Function_Name();
	printf("\n\n");
	printf("Is");
}

void Function_Name(void)
{
	//function prototypes
	void Function_My(void);

	//code
	Function_My();
	printf("\n\n");
	printf("Name");
}

void Function_My(void)
{
	//code
	printf("\n\n");
	printf("My");
}