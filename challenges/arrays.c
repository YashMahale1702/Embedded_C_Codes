#include <stdio.h>
#include<limits.h>

int second_largest(int *arr, int n){
    int max = INT_MIN, second_max = INT_MIN;
    
    for(int i = 0;i < n; i++){
        if(arr[i] > max){
            second_max = max;
            max = arr[i]; 
        }else if(arr[i] > second_max){
            second_max = arr[i];
        }
    } 

    return second_max;
}

void move_zeros_to_end(int *arr, int n){
    int read = 0, write = 0;
    int temp;

    for(;read < n; read++){
        if(arr[read] != 0){
            // if it is non zero then write and inc write
            temp = arr[write];
            arr[write] = arr[read];
            arr[read] = temp;
            write++; 
        }
    }

    for(int i = 0;i < n; i++){
        printf("%d ", arr[i]);
    }
}

void rotateBy_K(int k, int *arr, int size){
    if (size <= 0) {
        return;
    }

    int temp_arr[size];

    k = k % size;
    if (k < 0) {
        k += size;
    }
    int j = 0; // Index for temp_arr
    int start = size - k;

    printf("\n%d\n", k);

    printf("Before rotating by %d\n", k);
    for(int i = 0; i<size; i++){
        printf("%d ", arr[i]);
    }
    printf("\n");


    for(int i = start; i < size; i++){
        temp_arr[j] = arr[i];
        j++;
    }
    
    for(int i = 0; i < start; i++){
        temp_arr[j] = arr[i];
        j++;    
    }

    printf("After rotating by %d\n", k);
    for(int i = 0; i<size; i++){
        printf("%d ", temp_arr[i]);
    }
}

int main(){

    int arr[4] = {110, 5, 2, 6};
    printf("Second largest is %d\n", second_largest(arr, sizeof(arr)/sizeof(arr[0])));

    int arr1[6] = {1, 0 , 0, 2, 1, 0};
    int n  = sizeof(arr1) / sizeof(arr1[0]);
    move_zeros_to_end(arr1, n);
    
    int arr2[5] = {1,2,3,4,5};
    int size = sizeof(arr2) / sizeof(arr2[0]);
    rotateBy_K(5, arr2, size);
}