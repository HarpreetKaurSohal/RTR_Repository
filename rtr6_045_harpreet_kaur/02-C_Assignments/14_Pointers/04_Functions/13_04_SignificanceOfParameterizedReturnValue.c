#include<stdio.h>

enum {
	NEGATIVE = -1,
	ZERO,
	POSITIVE,
};

int main(void)
{
	//variable declaration	
	int a_hk;
	int b_hk;
	int answer_hk, ret_hk;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter value of a_hk : \n");
	scanf("%d", &a_hk);

	printf("Enter value of b_hk : \n");
	scanf("%d", &b_hk);

	ret_hk = Difference(a_hk, b_hk, &answer_hk);

	printf("Difference of %d and %d = %d\n", a_hk, b_hk, answer_hk);

	if (ret_hk == POSITIVE)
		printf("Difference of % d and %d is positive!\n", a_hk, b_hk);
	else if(ret_hk == NEGATIVE)
		printf("Difference of % d and %d is negative!\n", a_hk, b_hk);
	else
		printf("Difference of % d and %d is zero!\n", a_hk, b_hk);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}

int Difference(int x, int y, int* diff)
{
	//code
	*diff = x - y;

	if (*diff > 0)
		return(POSITIVE);
	else if (*diff < 0)
		return(NEGATIVE);
	else
		return(ZERO);
}