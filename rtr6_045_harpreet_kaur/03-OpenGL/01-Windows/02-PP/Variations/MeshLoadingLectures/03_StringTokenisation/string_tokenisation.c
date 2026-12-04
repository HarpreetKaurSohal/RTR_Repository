#include<stdio.h>
#include<stdlib.h>
#include<string.h>

int main(void) 
{
    char date_str[] = "13/11/2025";
    char vertex_entry[] = "v 1.1 2.2 3.3";

    char* token = NULL;
    char* date_seperator = "/";
    char* vertex_entry_seperator = " ";

    int day, month, year;
    float x, y, z;

    token = strtok(date_str, date_seperator);
    printf("token = %s\n", token);
    day = atoi(token);
    printf("day = %d\n", day);

    token = strtok(NULL, date_seperator);
    printf("token = %s\n", token);
    month = atoi(token);
    printf("month = %d\n", month);

    token = strtok(NULL, date_seperator);
    printf("token = %s\n", token);
    year = atoi(token);
    printf("year = %d\n\n", year);

    token = strtok(vertex_entry, vertex_entry_seperator);
    token = strtok(NULL, vertex_entry_seperator);
    printf("token = %s\n", token);
    x = atof(token);
    printf("version1 = %f\n", x);

    token = strtok(NULL, vertex_entry_seperator);
    printf("token = %s\n", token);
    y = atof(token);
    printf("version2 = %f\n", y);

    token = strtok(NULL, vertex_entry_seperator);
    printf("token = %s\n", token);
    z = atof(token);
    printf("version3 = %f\n\n", z);

    //tokenizing face entry
    char* face_entry = "f 11/12/13 14/15/16 17/18/19";
    char* face_entry_seperator_1 = " ";
    char* face_entry_seperator_2 = "/";
    char* top_level_token_1 = NULL;
    char* top_level_token_2 = NULL;
    char* top_level_token_3;
    int n;

    token = strtok(face_entry, face_entry_seperator_1);

    top_level_token_1 = strtok(NULL, face_entry_seperator_1);
    top_level_token_2 = strtok(NULL, face_entry_seperator_1);
    top_level_token_3 = strtok(NULL, face_entry_seperator_1);

    token = strtok(top_level_token_1, face_entry_seperator_2);
    printf("token = %s\n", token);
    n = atoi(token);
    printf("n= %d\n", n);

    token = strtok(NULL, face_entry_seperator_2);
    printf("token = %s\n", token);
    n = atoi(token);
    printf("n= %d\n", n);

    token = strtok(NULL, face_entry_seperator_2);
    printf("token = %s\n", token);
    n = atoi(token);
    printf("n= %d\n", n);

    token = strtok(top_level_token_2, face_entry_seperator_2);
    printf("token = %s\n", token);
    n = atoi(token);
    printf("n= %d\n", n);

    token = strtok(NULL, face_entry_seperator_2);
    printf("token = %s\n", token);
    n = atoi(token);
    printf("n= %d\n", n);

    token = strtok(NULL, face_entry_seperator_2);
    printf("token = %s\n", token);
    n = atoi(token);
    printf("n= %d\n", n);

    token = strtok(top_level_token_3, face_entry_seperator_2);
    printf("token = %s\n", token);
    n = atoi(token);
    printf("n= %d\n", n);

    token = strtok(NULL, face_entry_seperator_2);
    printf("token = %s\n", token);
    n = atoi(token);
    printf("n= %d\n", n);

    token = strtok(NULL, face_entry_seperator_2);
    printf("token = %s\n", token);
    n = atoi(token);
    printf("n= %d\n", n);

    return (EXIT_SUCCESS);
}