#include<stdio.h>
#include<stdint.h>
#include<stdlib.h>

void make_array(int **p, int n){
    int *temp = (int *)malloc(sizeof(int) * n);
    for(int i = 0; i< n; i++){ temp[i] = i * 10;}


    printf("Arr is pointing to %p\n", *p);
    *p = temp;
    printf("Address of temp in Heap %p\n", temp);
    printf("Arr is pointing to %p\n", *p);
}

int is_aligned(void *ptr, size_t alignment) {
    printf("Pointer addr %p\n", ptr);
    return ((uint64_t)ptr % alignment) == 0 ? 1 : 0;
}

int main(){

    int *arr = NULL;
    int n = 5;

    int *ptr = &n;

    printf("Is byte alinged : %d\n", is_aligned(ptr, sizeof(int)));

    // printf("Address of arr : %p, value pointed by arr : %d, Address of arr : %p\n", &arr, *arr, arr);
    // printf("Address of n : %p", &n);

    // make_array(&arr, n);


    // print the values
    // for(int i=0;i<n;i++){printf("%d ", arr[i]);}


    // printf("%d", );
    return 0;
}

