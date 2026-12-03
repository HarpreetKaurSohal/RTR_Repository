#include<stdio.h>

int main(void)
{
	//variable declaration
	int HK_a;
	int HK_b;
	int HK_c;
	int HK_result;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter first integer:");
	scanf("%d", &HK_a);
	printf("\n");
	printf("Enter second integer:");
	scanf("%d", &HK_b);
	printf("\n");
	printf("Enter third integer:");
	scanf("%d", &HK_c);
	printf("\n\n");

	printf("If answer = 0, it is 'false'.\n");
	printf("If answer = 1, it is 'true'.\n\n");

	HK_result = (HK_a <= HK_b) && (HK_b != HK_c);
	printf("LOGICAL AND (&&) : Answer is TRUE (1) if and only if BOTH conditions are true. \nThe answer is FALSE (0), if any one or both conditions are false.\n\n");
	printf("HK_a = %d is less than or equal to HK_b = %b AND HK_b = %d is not equal to HK_c = %d \tAnswer = %d\n\n", HK_a, HK_b, HK_b, HK_c, HK_result);

	HK_result = (HK_b >= HK_a) || (HK_a == HK_c);
	printf("LOGICAL OR (||) : Answer is FALSE (0) if and only if BOTH conditions are false. \nThe answer is TRUE (1), if any one or both conditions are true.\n\n");
	printf("HK_a = %d is greater than or equal to HK_a = %b OR HK_a = %d is equal to HK_c = %d \tAnswer = %d\n\n", HK_b, HK_a, HK_a, HK_c, HK_result);

	HK_result = !HK_a;
	printf("HK_a = %d and using logical NOT (!) operator on a gives result = %d\n\n", HK_a, HK_result);

	HK_result = !HK_b;
	printf("HK_b = %d and using logical NOT (!) operator on a gives result = %d\n\n", HK_b, HK_result);

	HK_result = !HK_c;
	printf("HK_c = %d and using logical NOT (!) operator on a gives result = %d\n\n", HK_c, HK_result);

	HK_result = (!(HK_a <= HK_b) && !(HK_b != HK_c));
	printf("Using LOGICAL NOT (!) on (a <= b) and also on (b != c) and then AND-ing them afterwards gives result = %d\n\n", HK_result);

	HK_result = !((HK_b >= HK_a) || (HK_a == HK_c));
	printf("Using LOGICAL NOT (!) on entire logical expression (b >= a) || (a == c) gives result = %d\n", HK_result);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");

	return(0);
}