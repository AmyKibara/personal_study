#include <stdio.h>
#include <stdlib.h>


/* int main(){
    float num1;
    float num2;
    char op;

    printf("Enter num1: ");
    scanf("%f", &num1);
    printf("Enter operator: ");
    scanf(" %c", &op);
    printf("Enter num2: ");
    scanf("%f", &num2);

    if(op == '+'){
        printf("result: %f", num1 + num2);
    }else if(op == '-'){
        printf("ans: %f", num1 - num2);
    }
    else if(op == '*'){
        printf("ans: %f", num1 * num2);
    }
    else if(op == '/'){
        printf("ans: %f", num1 / num2);
    }else{
        printf("wat...");
    }

    return 0;
} */


/* int main(){
    char grade = 'k';
    switch (grade){
        case 'A':
        printf("Sweet");
        break;
        case 'B':
        printf("Cute");
        break;
        case 'C':
        printf("Charmed");
        break;
        case 'D':
        printf("Alrighty");
        break;
        default :
        printf("wat...");

    }

    return 0;
} */


/* struct Student{
    char name[50];
    char pet[50];
    int age;
    float gpa;
};
int main(){
    struct Student student1;
    strcpy (student1.pet, "Kit");
    strcpy (student1.name, "Dawg");
    student1.age = 87;
    student1.gpa = 56.7;
    printf("%s", student1.pet);
    struct Student student2;
    strcpy (student2.pet, "Kiiop");
    strcpy (student2.name, "Dalg");
    student2.age = 7;
    student2.gpa = 5.7;
    printf("%s", student2.pet);
    return 0;
} */


/* int main(){
    int index = 1;
    while(index <= 5){
        printf("%d\n", index);
        index++;
    }
    do{
      printf("Hello Ricardo");
      index ++;
    }while(index <= 10);

    return 0;
} */

/* int main(){
    int secretNumber = 9;
    int guess = 0;
    int count = 0;
    int limit = 3;
    int out = 0;

    while(guess != secretNumber && out == 0 ){
        if(count < limit){
        printf("Enter yo number: ");
        scanf("%d", &guess);
        count ++;
        }else{
            out = 1;
        }
    }
    if (out == 1){
        printf("Out!");
    }else{
        printf("Sweet");
    }
    return 0;
}*/

/*  int main(){
    int luckyNumbers[]={1, 1, 2, 3, 5, 8, 13, 21};
    for(int i=0; i<=5; i++){
        printf("YOU HAVE %d lives to care for.\n", luckyNumbers[i] );
    }

    return 0;
}
 */
/* int main(){
    char digits[10] = "";
    printf("Enter thy holy name:\n");
    scanf("%s", digits);
    hello(digits, 70);
    hello("Timmy", 60);
    hello("Looka", 67);
    printf("peace", 40);
    return 0;
}
void hello(digits, age){
    printf("wozza %s, you are %d years old\n", digits, age);
} */

/* double cube(double num);
int main(){
    printf("Answer: %.1f", cube(3));
    return 0;
}
double cube(double num){
    //double result = num*num*num;
    //return result;
    return num*num;
} */

/* int main(){
    printf("%f\n",pow(7, 2.5));
    printf("%f\n",ceil(pow(7, 2.5)));
    printf("%f",floor(pow(7, 2.5)));
    return 0;
} */

/* int main(){
    char name[100]={};
    printf("enter name:\n");
    fgets(name, 100, stdin);
    printf("You are %s", name);
    return 0;
} */

/* int main(int num1, int num2){
    int result;
    if(num1 >num2){
        result = num1;
    }else{
        result = num2;
    }
    return result;
}
int main(){
    printf("Answer: %d", maim(3, 7));
    return 0;
} */

/* int main(){
    int i = 6;
    do{
        printf("Kit is cute \n");
        i++;
        printf("%d", i);
    }while (i < 5);
    return 0;
} */

/* int main(){
    int nums[3][2] = {
        {1,2},
        {3,4},
        {5,6}
    };
    /*printf("%d", nums[1][1]);
    int i, j;
    for(i = 0; i < 3; i++){
        for(j = 0; j < 2; j++){
            printf("%d \n", nums[i][j]);
        }
    }

    return 0;
} */

/* int main(){
    int age = 30;
    float gpa = 3.4;
    char grade ='A';

    printf("age address: %p\ngpa: %p\ngrade: %p\n", &age, &gpa, &grade);

    return 0;
} */

/* int main(){
    int age = 30;
    int * pAge = &age;
    float gpa = 3.4;
    float * pGpa = &gpa;
    char grade ='A';
    char *pGrade = &grade;

    printf("age's address: %p\n", &age);

    return 0;
} */

/* int main(){
    int age =10;
    int *pAge = &age;
    printf("%p\n", pAge);
    printf("%d\n", *pAge);
    printf("%d\n", *&age);
    printf("%p\n", &*&age);
    printf("%d\n", *&*&age);
    return 0;
} */

/* int main(){
    FILE * myfilename = fopen("employees.txt", "a");
    /* fprintf(myfilename, "Kit\nGumball\nDarwin\nAnais.");
    fprintf(myfilename, "\nKelly");
    fclose(myfilename);
    return 0;
} */

/* int main(){
    char lines[255];
    FILE * filingname = fopen("employees.txt", "r");

    fgets(lines, 255, filingname);
    fgets(lines, 255, filingname);
    printf("%s", lines);

    fclose(filingname);
    return 0;
}
 */

/* int main(){
    FILE * fillet = fopen("employees.txt", "r");
    char names[255];
    /* for (int i = 0; i < 255; i++){
        fgets(names, 255, fillet);
        printf("%s", names);
    }
   while(fgets(names, 255, fillet) != NULL){
    printf("%s", names);
   }

    fclose(fillet);
    return 0;
} */

/* int main(){
    FILE * namedfile = fopen("C:\\Users\\user\\OneDrive\\Documents\\Lorem.docx", "r");
    char string[10000];
    while (fgets(string, 10000, namedfile) != NULL){
        printf("%s", string);
    }
    fclose(namedfile);
    return 0;

}
 */


/* int main(){
    int scores[10] = {1, 1, 2, 3, 5, 8, 13, 32};
    printf("%d", scores[5]);
    return 0;
    sayHi("Cleo", 45);
    sayHi("Staceo", 25);
}

void sayHi(char name[], int age){
    printf("wozzzaaahh %s, I am %d feet tall \n", name, age);
} */

/* double cube(double number){
    return number * 2;
}
int main(){
    printf("Ans: %f", cube(7));
    return 0;
} */

/* int max(int num1, int num2){
    int result = 0;
    if(num1 > num2){
        result = num1;
    }else{
        result = num2;
    }
    return result;
}
int main(){
    printf("%d", max(40, 15));
    return 0;
} */

/* #include <stdio.h>
int main(){
    for(int i=1; i<= 10; i++){
        if( i%2 == 0){
            continue;
        }
        printf("%d", i);
    }
    printf("Complete \n");
    return 0;
} */

/* #include <stdio.h>
#include <stdlib.h>

int main() {
    for (int i = 0; i < 10; i++) {
        if (i == 5) {
            printf("Exiting loop at i = %d\n", i);
            exit(1); // Terminate the program
        }
        printf("i = %d\n", i);
    }

    printf("Loop completed.\n"); // This line will not be reached

    return 0;
} */

/* #include <stdio.h>
int main(){
    for(int num = 2; num<=100; num++){
        int i, count = 0;
        for(i = 1; i<=num; i++){
            if(num % i == 0){
                count++;
            }
            if(count > 2){
                continue;
            }
        }
        if(count == 2){
            printf("%d\n", num);
        }
    }
   return 0;   
} */

/* #include <stdio.h>
//ASSUMES ARRAY SORTED IN ASCENDING ORDER
int search(int arr[], int l, int r, int x){
    while(l <= r){
    int m = l + (r - l)/2;
    if(arr[m] == x){
        return m;
    }
    else if(arr[m] < x){
        l = m + 1;
    }else{
        r = m - 1;
    }
    }
    return -1;
}

int main(){
    int data[] = {2,3,5,7,9,11,23};
    int n = sizeof(data)/sizeof(data[0]);
    int x;
    printf("Search for: ");
    scanf("%d", &x);
    int result = search(data, 0, n-1, x);
    if(result == -1){
        printf("not found.");
    }else{
        printf("found at index: %d", result);
    }
    return 0;
} */

/* #include <stdio.h>
//SEQUENTIAL
int search(int arr[], int n, int x){
    for(int i=0; i<n; i++){
        if(arr[i]==x){
            return i; // returns element index
        }
    }
    return -1; // not found
}
int main(){
    int data[]={2,6,3,4,5,8,21};
    int n = sizeof(data)/sizeof(data[0]);
    int x;
    printf("Search for: ");
    scanf("%d", &x);
    int result = search(data, n, x);
    if(result == -1){
        printf("not found.");
    }else{
        printf("found at index: %d", result);
    }
    return 0;
}
 */
/* #include <stdio.h>

void insertionSort(int arr[], int n) {
    int i, key, j;
    for (i = 1; i < n; i++) {
        key = arr[i]; // stores current element
        j = i - 1; // j=index before current element

        //Move elements of arr[0..i-1], that are 
        //greater than key, to one position ahead 
        //of their current position
        while (j >= 0 && arr[j] > key) {
            //if greater arr.j shifts to right and j decrements
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
        //inserts key to correct position
    }
} */

/* // Function to print an array
void printArray(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Driver program
int main() {
    int arr[] = {12, 11, 13, 5, 6};
    int n = sizeof(arr) / sizeof(arr[0]);

    insertionSort(arr, n);
    printArray(arr, n);

    return 0;
} */

/* #include <stdio.h>
int main(){
    int arr[] = {22, 56, 7, 6, 8, 55, 90, 21};
    int size = sizeof(arr)/sizeof(arr[0]);
    int largest = arr[0];
    int smallest = arr[0];
    for(int i = 1; i < size; i++){
        if(arr[i] > largest){
            largest = arr[i];
        }
        if(arr[i] < smallest){
            smallest = arr[i];
        }
    }
    printf("The largest be: %d \n", largest);
    printf("The smallest be: %d", smallest);
    return 0;
} */

/* #include <stdio.h>
//BUBBLE SORT
int main(){
    int arr[] = {9, 3, 4, 5, 6, 8, 7, 2, 1};
    int size = sizeof(arr)/ sizeof(arr[0]);
    for(int i = 0; i < size - 1; i++){
       for(int j =i + 1;j<size; j++){
        if(arr[j] < arr[i]){
            //swapping smaller j with i
            int temp = arr[i];
            arr [i] = arr[j];
            arr[j] = temp;
        }
       }
    }
    for(int i = 0; i<size; i++){
        printf("%d \n",arr[i]);
    }
    
} */

/* //Binary
#include <stdio.h>
int search(int arr[], int low, int high, int num);
int main(){
    int arr[]={1, 3, 5, 7, 9, 11, 13};
    int size = sizeof(arr)/ sizeof(arr[0]);
    int num;
    printf("Enter desired:\n");
    scanf("%d", &num);
    int result= search(arr, 0, size - 1, num);
    if (result != -1){
       printf("Found at index %d", result); 
    }else{
        printf("Not found.");
    }
    return 0;
} 
int search(int arr[], int low, int high, int num){
int mid = low + (high - low)/2;
    if(arr[mid] == num){
        return mid;
    }else if(arr[mid] > num){
        return search(arr, low, mid -1, num);
    }else if(arr[mid] < num){
        return search(arr, mid + 1, high, num);
    }else{
        return -1;
    }
} */


//{
    #include <stdio.h>
// #include <stdlib.h>

// #define NUM_STUDENTS 50
// #define NUM_UNITS 6
// #define NUM_TESTS 3



// int main() {
//     float calculate_average(float scores[], int tests);
//     float sum = 0.0;
//     for (int i = 0; i < NUM_TESTS; i++) {
//         sum += scores[i];
//     }
//     return sum / NUM_TESTS;
// }
// float averages[NUM_STUDENTS][NUM_UNITS];
// for (int student = 0; student < NUM_STUDENTS; student++) {
//         printf("\nEntering scores for student %d:\n", student + 1);
//         for (int unit = 0; unit < NUM_UNITS; unit++) {
//             printf("  Unit %d:\n", unit + 1);
//             float test_scores[NUM_TESTS];
//             for (int test = 0; test < NUM_TESTS; test++) {
//                 printf("    Enter score for Test %d: ", test + 1);
//                 scanf("%f", &test_scores[test]);
//             }
//             averages[student][unit] = calculate_average(test_scores, NUM_TESTS);
//         }
//     }
//     printf("\nAverage scores for each student:\n");
//     for (int student = 0; student < NUM_STUDENTS; student++) {
//         printf("\nStudent %d averages:\n", student + 1);
//         for (int unit = 0; unit < NUM_UNITS; unit++) {
//             printf("  Unit %d Average: %.2f\n", unit + 1, averages[student][unit]);
//         }
//     }

//     return 0;
// }

//}


/* float Average(int tests[]) {
    int sum = 0;
    for (int i = 0; i < 3; i++) {
        sum += tests[i];
    }
    return (float)sum / 3;
}

int main() {
    int students[50] = {0};
    int tests[3] = {0};
    float score;
    float averages[50];
    for (int i = 0; i < 50; i++) {
        for (int j = 0; j < 3; j++) {
            printf("Enter Student %d, test %d score: ", i + 1, j + 1);
            scanf("%f", &score);
            tests[j] = score;
        }
        averages[i] = Average(tests);
    }
    float unitAverage = 0;
    for (int i = 0; i < 50; i++) {
        unitAverage += averages[i];
    }
    unitAverage /= 50;
    printf("Unit average: %.2f\n", unitAverage);
    return 0;
}
 */

 /* int main()
{
    char firstname[] = "Samantha";
    int age = 14;
    const float pool = 13.8;
    printf("My name is %s\n and I am %d years old, or rather %f.", firstname , age, pool);
    int age;
    printf("Enter thy holy name:- \n");
    scanf("%d", &age);
    printf("You have %d years\n", age);
    double approx;
    char mantra[20];
    printf("give:");
    scanf("%lf", &approx);
    fgets(mantra, 20, stdin);
    printf("%f","%s", approx, mantra);
    return 0;
} */

/* #include <stdio.h>

struct Subject {
    char code[10];
    char title[50];
    int score;
};

int main() {
    int numSubjects, totalScore = 0;
    float average;

    printf("Enter the number of subjects: ");
    scanf("%d", &numSubjects);

    struct Subject subjects[numSubjects];

    printf("\n");
    for (int i = 0; i < numSubjects; i++) {
        printf("Enter details for Subject %d:\n", i + 1);
        printf("  Unit Code: ");
        scanf("%s", subjects[i].code);
        printf("  Title: ");
        scanf("%s", subjects[i].title);
        printf("  Score: ");
        scanf("%d", &subjects[i].score);
        totalScore += subjects[i].score;
    }

    average = (float)totalScore / numSubjects;

    printf("\n\n--------------------------------------------------\n");
    printf("|  Unit Code  |  Title  |  Score  |  Grade  |  Remarks  |\n");
    printf("--------------------------------------------------\n");

    for (int i = 0; i < numSubjects; i++) {
        printf("|  %-10s  |  %-20s  |  %-6d  |  ", subjects[i].code, subjects[i].title, subjects[i].score);

        if (subjects[i].score >= 70) {
            printf("  A  |  Excellent  |\n");
        } else if (subjects[i].score >= 60) {
            printf("  B  |  Good       |\n");
        } else if (subjects[i].score >= 50) {
            printf("  C  |  Average    |\n");
        } else if (subjects[i].score >= 40) {
            printf("  D  |  Pass       |\n");
        } else {
            printf("  F  |  Fail       |\n");
        }
    }

    printf("--------------------------------------------------\n");
    printf("Average Score: %.2f\n", average);

    if (average >= 70) {
        printf("Overall Grade: A\nRemarks: Excellent\n");
    } else if (average >= 60) {
        printf("Overall Grade: B\nRemarks: Good\n");
    } else if (average >= 50) {
        printf("Overall Grade: C\nRemarks: Average\n");
    } else if (average >= 40) {
        printf("Overall Grade: D\nRemarks: Pass\n");
    } else {
        printf("Overall Grade: F\nRemarks: Fail\n");
    }

    return 0;
} */



/* int main(){
int students[50] = {};
int tests [3] = {};
float score;
for(int i=0; i<3; i++){
        for(int ix=0; ix<50; ix++){
          printf("Enter score for test %d: \n", i+1);
    scanf("%f", score);
    students[ix] = score;
    tests[i] += score;
        }
}
float averageA = 0, averageB = 0, averageC = 0;
    for (int i = 0; i < 50; i++) {
        averageA += students[i];
        averageB += tests[0];
        averageC += tests[1];
    }
    averageA /= 50;
    averageB /= 50;
    averageC /= 50;

    printf("Average score for test a: %.2f\n", averageA);
    printf("Average score for test b: %.2f\n", averageB);
    printf("Average score for test c: %.2f\n", averageC);
return 0;
}

 */

 /* #include <stdio.h>
#include <string.h>

#define MAX_STUDENTS 100

struct Student {
    char name[50];
    float score1, score2, score3, average;
};

int main() {
    struct Student students[MAX_STUDENTS];
    int numStudents = 0;

    while (1) {
        printf("Enter student name (or 'q' to quit): ");
        scanf("%s", students[numStudents].name);

        if (strcmp(students[numStudents].name, "q") == 0) {
            break;
        }

        printf("Enter scores 1, 2, and 3: ");
        scanf("%f %f %f", &students[numStudents].score1,
                           &students[numStudents].score2,
                           &students[numStudents].score3);

        students[numStudents].average = (students[numStudents].score1 +
                                         students[numStudents].score2 +
                                         students[numStudents].score3) / 3;

        numStudents++;

        if (numStudents == MAX_STUDENTS) {
            printf("Maximum number of students reached.\n");
            break;
        }
    }

    printf("\nStudent List:\n");
    printf("Name\tScore 1\tScore 2\tScore 3\tAverage\n");
    for (int i = 0; i < numStudents; i++) {
        printf("%s\t%.2f\t%.2f\t%.2f\t%.2f\n",
               students[i].name,
               students[i].score1,
               students[i].score2,
               students[i].score3,
               students[i].average);
    }

    return 0;
} */
