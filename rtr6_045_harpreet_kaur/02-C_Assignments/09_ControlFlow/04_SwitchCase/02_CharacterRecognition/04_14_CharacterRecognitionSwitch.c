#include <stdio.h>//for printf
#include <conio.h>//for getch

//ASCII values for 'A'-'Z' => 65 to 90
#define CHAR_ALPHABET_UPPER_CASE_BEGINNING 65
#define CHAR_ALPHABET_UPPER_CASE_ENDING 90

//ASCII values for 'a'-'z' => 97 to 112
#define CHAR_ALPHABET_LOWER_CASE_BEGINNING 97
#define CHAR_ALPHABET_LOWER_CASE_ENDING 122

//ASCII values for '0'-'9' => 48 to 57
#define CHAR_DIGIT_BEGINNING 48
#define CHAR_DIGIT_ENDING 57

int main()
{
    //variable declaration
    int ch_value;
    char ch;

    //code
    printf("\n\n");
    printf("*******************************************************************\n");
    printf("RTR2024-045, Harpreet Kaur");
    printf("\n\n");

    printf("Enter Character : ");
    ch = getch();

    printf("\n");

    switch (ch)
    {
    case 'A':
    case 'a':
    case 'E':
    case 'e':
    case 'I':
    case 'i':
    case 'O':
    case 'o':
    case 'U':
    case 'u':
        printf("Character '%c' Entered By You, Is A VOWEL CHARACTER From The English Alphabet !!!!\n", ch);
        break;

    default:
        ch_value = (int)ch;

        if ((ch_value >= CHAR_ALPHABET_UPPER_CASE_BEGINNING && ch_value <=
            CHAR_ALPHABET_UPPER_CASE_ENDING) || (ch_value >=
                CHAR_ALPHABET_LOWER_CASE_BEGINNING && ch_value <=
                CHAR_ALPHABET_LOWER_CASE_ENDING))
        {
            printf("Character '%c' Entered By You, Is A CONSONANT CHARACTER From The English Alphabet !!!!\n", ch);
        }

        else if (ch_value >= CHAR_DIGIT_BEGINNING && ch_value <=
            CHAR_DIGIT_ENDING)
        {
            printf("Character '%c' Entered By You, Is A DIGIT CHARACTER !!!!\n", ch);
        }

        else
        {
            printf("Character '%c' Entered By You, Is A SPECIAL CHARACTER !!!!\n", ch);
        }
        break;
    }

    printf("\nSwitch Case Block Complete !!!!\n");

    printf("\n\n");
    printf("*******************************************************************");
    printf("\n\n");
    return(0);
}