#include<stdio.h>
// #include"bubbleSort.h"

void bubbleSort(int *arr, int n);
void display(int *arr, int n);
void swap(int *p, int *q);
void InsertionSort(int *arr, int n);
void quickSort(int *arr, int n);


int main(){

    int arr[] = {6,7,3,8,5};
    int n = sizeof(arr) !=0 ? sizeof(arr) / sizeof(arr[0]) : 0;


    bubbleSort(arr, n);
    display(arr, n);

    int arr2[] = {6,7,3,8,5};
    InsertionSort(arr, n);
    display(arr, n);
}

void display(int *arr, int n){
    for(int i = 0;i < n ;i++){
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void swap(int *p, int *q){
    int temp = *p;
    *p = *q;
    *q = temp;
}


// Bubble sort algo
void bubbleSort(int *arr, int n){

    int flag = 0;

    for(int i = 0; i < n-1; i++){
        flag = 0;

        for(int j = 0; j < n-1-i ; j++){
            // if greater then swap
            if(arr[j] > arr[j+1]){
                swap(&arr[j], &arr[j+1]);
                flag = 1;
            }
        }

        // check after each pass if there was no swap. 
        // if there was no swap then it is in sorted position
        if(flag == 0) return;
    }
}

// Insertion sort Algo
void InsertionSort(int *arr, int n){
    // go from 1 - n; as the 0th index is already considerd sorted, just window of 1
    // after every pass increase the window by 1
    for(int i = 1; i < n; i++){
        
        // window is from (0 -> ith pos - 1) (j), in this window swap and sort this window
        int ele = arr[i];
        int j = i - 1;
        // continue if it is within range and cur ele is smaller => so that we can swap
        while(j >= 0 && arr[j] > ele){
            arr[j+1] = arr[j];
            j--;
        }
        arr[j + 1] = ele;
        // 
    }
}

// quick sort
void quickSort(int *arr, int n){
    
}