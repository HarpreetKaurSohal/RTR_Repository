#include <stdio.h>

int main(void)
{
	//function declaration
	void MathematicalOperations(int, int, int*, int*, int*, int*, int*);

	//variable declarations
	int a_hk;
	int b_hk;
	int answer_sum_hk;
	int answer_difference_hk;
	int answer_product_hk;
	int answer_quotient_hk;
	int answer_remainder_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter value of a_hk : \n");
	scanf("%d", &a_hk);

	printf("Enter value of b_hk : \n");
	scanf("%d", &b_hk);

	MathematicalOperations(a_hk, b_hk, &answer_sum_hk, &answer_difference_hk, &answer_product_hk, &answer_quotient_hk, &answer_remainder_hk);

	printf("\n*******************RESULTS*********************\n");
	printf("Sum = %d\n", answer_sum_hk);
	printf("Difference = %d\n", answer_difference_hk);
	printf("Product = %d\n", answer_product_hk);
	printf("Quotient = %d\n", answer_quotient_hk);
	printf("Remainder = %d\n", answer_remainder_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

void MathematicalOperations(int x, int y, int* sum, int* difference, int* product, int* quotient, int* remainder)
{
	//code
	*sum = x + y;
	*difference = x - y;
	*product = x * y;
	*quotient = x / y;
	*remainder = x % y;
}