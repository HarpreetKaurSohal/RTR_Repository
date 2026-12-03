#include<stdio.h>

int main(void)
{
	//variable declaration
	int iArrayOne_hk[10];
	int iArrayTwo_hk[10];

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	//iArray_One
	iArrayOne_hk[0] = 3;
	iArrayOne_hk[1] = 6;
	iArrayOne_hk[2] = 9;
	iArrayOne_hk[3] = 12;
	iArrayOne_hk[4] = 15;
	iArrayOne_hk[5] = 18;
	iArrayOne_hk[6] = 21;
	iArrayOne_hk[7] = 24;
	iArrayOne_hk[8] = 27;
	iArrayOne_hk[9] = 30;

	printf("Piece meal assignment and display of elements to array iArrayOne_hk[]: \n\n");
	printf("1st Element of array iArrayOne_hk[] or element at 0th index is %d\n", iArrayOne_hk[0]);
	printf("2nd Element of array iArrayOne_hk[] or element at 1st index is %d\n", iArrayOne_hk[1]);
	printf("3rd Element of array iArrayOne_hk[] or element at 2nd index is %d\n", iArrayOne_hk[2]);
	printf("4th Element of array iArrayOne_hk[] or element at 3rd index is %d\n", iArrayOne_hk[3]);
	printf("5th Element of array iArrayOne_hk[] or element at 4th index is %d\n", iArrayOne_hk[4]);
	printf("6th Element of array iArrayOne_hk[] or element at 5th index is %d\n", iArrayOne_hk[5]);
	printf("7th Element of array iArrayOne_hk[] or element at 6th index is %d\n", iArrayOne_hk[6]);
	printf("8th Element of array iArrayOne_hk[] or element at 7th index is %d\n", iArrayOne_hk[7]);
	printf("9th Element of array iArrayOne_hk[] or element at 8th index is %d\n", iArrayOne_hk[8]);
	printf("10th Element of array iArrayOne_hk[] or element at 9th index is %d\n\n", iArrayOne_hk[9]);

	//iArray_Two
	printf("Enter 1st Element of array:");
	scanf("%d", &iArrayTwo_hk[0]);
	printf("Enter 2nd Element of array:");
	scanf("%d", &iArrayTwo_hk[1]);
	printf("Enter 3rd Element of array:");
	scanf("%d", &iArrayTwo_hk[2]);
	printf("Enter 4th Element of array:");
	scanf("%d", &iArrayTwo_hk[3]);
	printf("Enter 5th Element of array:");
	scanf("%d", &iArrayTwo_hk[4]);
	printf("Enter 6th Element of array:");
	scanf("%d", &iArrayTwo_hk[5]);
	printf("Enter 7th Element of array:");
	scanf("%d", &iArrayTwo_hk[6]);
	printf("Enter 8th Element of array:");
	scanf("%d", &iArrayTwo_hk[7]);
	printf("Enter 9th Element of array:");
	scanf("%d", &iArrayTwo_hk[8]);
	printf("Enter 10th Element of array:");
	scanf("%d", &iArrayTwo_hk[9]);

	printf("Piece meal user input assignment and display of elements to array iArrayTwo_hk[]: \n\n");
	printf("1st Element of array iArrayTwo_hk[] or element at 0th index is %d\n", iArrayTwo_hk[0]);
	printf("2nd Element of array iArrayTwo_hk[] or element at 1st index is %d\n", iArrayTwo_hk[1]);
	printf("3rd Element of array iArrayTwo_hk[] or element at 2nd index is %d\n", iArrayTwo_hk[2]);
	printf("4th Element of array iArrayTwo_hk[] or element at 3rd index is %d\n", iArrayTwo_hk[3]);
	printf("5th Element of array iArrayTwo_hk[] or element at 4th index is %d\n", iArrayTwo_hk[4]);
	printf("6th Element of array iArrayTwo_hk[] or element at 5th index is %d\n", iArrayTwo_hk[5]);
	printf("7th Element of array iArrayTwo_hk[] or element at 6th index is %d\n", iArrayTwo_hk[6]);
	printf("8th Element of array iArrayTwo_hk[] or element at 7th index is %d\n", iArrayTwo_hk[7]);
	printf("9th Element of array iArrayTwo_hk[] or element at 8th index is %d\n", iArrayTwo_hk[8]);
	printf("10th Element of array iArrayTwo_hk[] or element at 9th index is %d\n", iArrayTwo_hk[9]);

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}