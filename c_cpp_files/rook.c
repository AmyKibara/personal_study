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

/* get input, store in array, if array full, creat array with double.size of previous array, easy enough */
/* #include <stdio.h>
#include <stdlib.h>

int main(){
    int num1;
    int num2;
    int arr[] = {num1, num2};
    printf("Enter a number: \n");
    scanf("%d", &num1);
    printf("Enter another number: \n");
    scanf("%d", num2);
    return 0;
} */
