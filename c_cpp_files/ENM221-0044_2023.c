#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(){

    /* GETTING UNIT CODE AND TITLE */
    char unitCode[100] = "";
    char title[100] = "";
    printf("Enter unit code:");
    scanf("%s", unitCode);
    printf("Enter title:");
    scanf("%s", title);


    /* GETTING NUMBER OF STUDENTS IN THE CLASS AND NUMBER OF TESTS DONE */
    int students = 0;
    printf("Enter no. of students in the class: ");
    scanf("%d", &students);
    int tests = 0;
    printf("Enter number of tests done: ");
    scanf("%d", &tests);
    for(int i=0; i < students; i++){


    /* GETTING AVERAGE SCORE */
    float* testScores = (float*)malloc(tests * sizeof(float));
    for (int j = 0; j < tests; j++) {
        printf("Enter score obtained in test %d for student %d : ", j + 1, i + 1);
        scanf("%f", &testScores[j]);
    }
    float sum = 0;
    for(int k = 0; k < tests; k++){
        sum += testScores[k];
    }
    float average = sum / tests;

    /* GETTING GRADE AND REMARKS */
    char grade[2] = "";
    char remarks[20] = "";
    if (average >=70 && average<=100){
       strcpy(grade, "A");
       strcpy (remarks, "Excellent");
    }else if(average >=60 && average < 70){
        strcpy(grade, "B");
        strcpy (remarks, "Good");
    }else if(average >=50 && average< 60){
        strcpy(grade, "C");
        strcpy (remarks, "Average");
    }else if(average >=40 && average< 50){
        strcpy(grade, "D");
        strcpy (remarks, "Pass");
    }else if(average < 40 ){
        strcpy(grade, "F");
        strcpy (remarks, "Fail");
    }
    /* FINAL RESULT */
    printf("Result for Student %d:\n|Unit code:%s | Title:%s | Score:%.2f | Grade:%s | Remarks:%s |\n", i + 1, unitCode, title, average, grade, remarks);
    free(testScores);
    }
    return 0;
}

/* MOCK RESULTS
Enter unit code:SMA2170
Enter title:ALGEBRA
Enter no. of students in the class: 3
Enter number of tests done: 2
Enter score obtained in test 1 for student 1 : 50
Enter score obtained in test 2 for student 1 : 89
Result for Student 1:
|Unit code:SMA2170 | Title:ALGEBRA | Score:69.50 | Grade:B | Remarks:Good |
Enter score obtained in test 1 for student 2 : 40
Enter score obtained in test 2 for student 2 : 36
Result for Student 2:
|Unit code:SMA2170 | Title:ALGEBRA | Score:38.00 | Grade:F | Remarks:Fail |
Enter score obtained in test 1 for student 3 : 78
Enter score obtained in test 2 for student 3 : 32
Result for Student 3:
|Unit code:SMA2170 | Title:ALGEBRA | Score:55.00 | Grade:C | Remarks:Average |

Process returned 0 (0x0)   execution time : 32.801 s
 */

 