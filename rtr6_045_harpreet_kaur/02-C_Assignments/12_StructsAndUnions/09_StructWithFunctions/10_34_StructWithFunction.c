#include<stdio.h>

//defining struct
struct MyData
{
	int i_hk;
	float f_hk;
	double d_hk;
	char c_hk;
};

int main(void)
{
	//function prototype
	struct MyData AddStructMembers(struct MyData, struct MyData, struct MyData);

	//variable declaration
	struct MyData data1_hk, data2_hk, data3_hk, answer_data_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//data1
	printf("****************Data 1***************\n");
	printf("Enter integer value for i of struct MyData data1_hk : ");
	scanf("%d", &data1_hk.i_hk);
	printf("Enter float value for i of struct MyData data1_hk : ");
	scanf("%f", &data1_hk.f_hk);
	printf("Enter double value for i of struct MyData data1_hk : ");
	scanf("%lf", &data1_hk.d_hk);
	printf("Enter char value for i of struct MyData data1_hk : ");
	data1_hk.c_hk = getch();
	printf("%c\n\n", data1_hk.c_hk);

	//data2
	printf("****************Data 2***************\n");
	printf("Enter integer value for i of struct MyData data2_hk : ");
	scanf("%d", &data2_hk.i_hk);
	printf("Enter float value for i of struct MyData data2_hk : ");
	scanf("%f", &data2_hk.f_hk);
	printf("Enter double value for i of struct MyData data2_hk : ");
	scanf("%lf", &data2_hk.d_hk);
	printf("Enter char value for i of struct MyData data2_hk : ");
	data2_hk.c_hk = getch();
	printf("%c\n\n", data2_hk.c_hk);

	//data3
	printf("****************Data 3***************\n");
	printf("Enter integer value for i of struct MyData data3_hk : ");
	scanf("%d", &data3_hk.i_hk);
	printf("Enter float value for i of struct MyData data3_hk : ");
	scanf("%f", &data3_hk.f_hk);
	printf("Enter double value for i of struct MyData data3_hk : ");
	scanf("%lf", &data3_hk.d_hk);
	printf("Enter char value for i of struct MyData data3_hk : ");
	data3_hk.c_hk = getch();
	printf("%c\n\n", data3_hk.c_hk);

	answer_data_hk = AddStructMembers(data1_hk, data2_hk, data3_hk);

	printf("\n\n");
	printf("**********************ANSWER***********************\n");
	printf("answer_data_hk.i_hk = %d\n", answer_data_hk.i_hk);
	printf("answer_data_hk.f_hk = %f\n", answer_data_hk.f_hk);
	printf("answer_data_hk.d_hk = %lf\n", answer_data_hk.d_hk);

	answer_data_hk.c_hk = data1_hk.c_hk;
	printf("answer_data_hk.c_hk (from data 1) = %c\n", answer_data_hk.c_hk);

	answer_data_hk.c_hk = data2_hk.c_hk;
	printf("answer_data_hk.c_hk (from data 2) = %c\n", answer_data_hk.c_hk);

	answer_data_hk.c_hk = data3_hk.c_hk;
	printf("answer_data_hk.c_hk (from data 3) = %c\n", answer_data_hk.c_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

struct MyData AddStructMembers(struct MyData md_one, struct MyData md_two, struct MyData md_three)
{
	//variable declaration
	struct MyData answer;

	//code
	answer.i_hk = md_one.i_hk + md_two.i_hk + md_three.i_hk;
	answer.f_hk = md_one.f_hk + md_two.f_hk + md_three.f_hk;
	answer.d_hk = md_one.d_hk + md_two.d_hk + md_three.d_hk;

	return (answer);
}