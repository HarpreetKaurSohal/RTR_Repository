#include<stdio.h>
#include<ctype.h>
#include<string.h>

#define MAX_STRING_LENGTH 1024

struct CharacterCount
{
	char ch;
	int ch_count;
} character_and_count[] = {{'A', 0},
							{'B', 0},
							{'C', 0},
							{'D', 0},
							{'E', 0},
							{'F', 0},
							{'G', 0},
							{'H', 0},
							{'I', 0},
							{'J', 0},
							{'K', 0},
							{'L', 0},
							{'M', 0},
							{'N', 0},
							{'O', 0},
							{'P', 0},
							{'Q', 0},
							{'R', 0},
							{'S', 0},
							{'T', 0},
							{'U', 0},
							{'V', 0},
							{'W', 0},
							{'X', 0},
							{'Y', 0},
							{'Z', 0}};

#define SIZE_OF_ENTIRE_ARRAY_OF_STRUCTS sizeof(character_and_count)
#define SIZE_OF_ONE_STRUCT_FROM_ARRAY_OF_STRUCT sizeof(character_and_count[0])
#define NUM_ELEMENTS_IN_ARRAY (SIZE_OF_ENTIRE_ARRAY_OF_STRUCTS / SIZE_OF_ONE_STRUCT_FROM_ARRAY_OF_STRUCT)

int main(void)
{
	//variable declaration
	char str_hk[MAX_STRING_LENGTH];
	int i_hk, j_hk, actual_string_length_hk = 0;

	//code
	printf("\n\n");
	printf("*******************************************************************\n");
	printf("RTR2024-045, Harpreet Kaur");
	printf("\n\n");

	printf("Enter a string : \n");
	gets_s(str_hk, MAX_STRING_LENGTH);

	actual_string_length_hk = strlen(str_hk);

	printf("The string you have entered is : \n");
	printf("%s\n", str_hk);

	for (i_hk = 0; i_hk < actual_string_length_hk; i_hk++)
	{
		for (j_hk = 0; j_hk < NUM_ELEMENTS_IN_ARRAY; j_hk++)
		{
			str_hk[i_hk] = toupper(str_hk[i_hk]);
			if (str_hk[i_hk] == character_and_count[j_hk].ch)
				character_and_count[j_hk].ch_count++;
		}
	}

	printf("\n\n");
	printf("The number of occurences of all characters from the alphabet are as follows: \n");
	for (i_hk = 0; i_hk < NUM_ELEMENTS_IN_ARRAY; i_hk++)
	{
		printf("Character %c = %d\n", character_and_count[i_hk].ch, character_and_count[i_hk].ch_count);
	}

	printf("\n\n");
	printf("*******************************************************************");
	printf("\n\n");
	return(0);
}