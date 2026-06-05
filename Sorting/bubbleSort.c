#include"bubbleSort.h"

void swap(int *p, int *q){
    int temp = *p;
    *p = *q;
    *q = temp;
}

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