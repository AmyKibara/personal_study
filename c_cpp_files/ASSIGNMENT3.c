#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/* DECLARING VARIABLES */
char response[10];
struct Student
{
char name[100];
float score1;
float score2;
float score3;
float average;
};
int count = 0;
struct Student student[100];
/* FUNCTION FOR GETTING RESPONSE */

int entry(){
       printf("Enter test scores for new student? (Y/N) \n");
       scanf("%s", response);
       return 0;
}
int executer(){
/* GETTING TEST SCORES */
    while (strcmp(response, "Y")==0 || strcmp(response, "y")==0){
    printf("Enter student's first name: ");
    scanf("%s", student[count].name);
    printf("Enter score 1: \n");
    scanf("%f", &student[count].score1);
    printf("Enter score 2: \n");
    scanf("%f", &student[count].score2);
    printf("Enter score 3: \n");
    scanf("%f", &student[count].score3);

    /* GETTING AVERAGE */

    float sum = student[count].score1 + student[count].score2 + student[count].score3;
    student[count].average = sum / 3;
    printf("Average = %f \n", student[count].average);
    count++;
    entry();
    }
}

int main(){
    entry();
    executer();
    /* WHEN RESPONSE != Y */

    if(strcmp(response, "N")==0 || strcmp(response, "n")==0){
        printf("Done! \n");
    }else{
        printf("Invalid response. Please enter 'Y' or 'N'\n");
        entry();
        executer();
    }

    /* LIST OF RESULTS */
    printf("Table of results\n");
    printf("Name\tScore 1\tScore 2\tScore 3\tAverage\t\n");
    for(int i = 0; i < count; i++){
        printf("%s\t%.2f\t%.2f\t%.2f\t%.2f\n", student[i].name, student[i].score1,student[i].score2, student[i].score3, student[i].average);
    }
    return 0;
}
