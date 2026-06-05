#include "string.h"
#include "stdio.h"
#include "stdint.h"
#include "stdlib.h"

#define REG         ((volatile uint32_t *)0xE000E000) 

void some_func(void){
    printf("Something");
}

typedef int my_int;
typedef void (*fp)(void);

my_int x = 10;

fp arr_fp[10] = {some_func};

// void concat_strings(char *str1, const char *str2)
// {
//     int str1_end = 0;
//     int *str1_end_ptr = &str1_end;
//     for (; str1[*str1_end_ptr] != '\0'; (*str1_end_ptr)++)
//         ;

//     for (int i = 0; i < strlen(str2); i++)
//     {
//         str1[*str1_end_ptr] = *(str2 + i);
//         (*str1_end_ptr)++;
//     }

//     str1[*str1_end_ptr] = '\0';
//     printf("String : %s", str1);
// }

typedef enum http_code
{
    HTTP_BAD_REQUEST = 400,
    HTTP_UNAUTHORIZED = 401,
    HTTP_NOT_FOUND = 404,
    HTTP_TEAPOT = 418,
    HTTP_INTERNAL_SERVER_ERROR = 500
} http_error_code_t;

struct sensor
{
    int id;
    char *name;
};

int add(int x, int y){
    return x + y;
}

// int find_max(const int *arr, int len){
//     // find max

//     // try modifying
//     arr[0] = 10; // should throw error
// }

int main()
{

    // char str1[] = "Hello";
    // char str2[] = " World";

    // // concat_strings(str1, str2);

    // http_error_code_t error_code = HTTP_BAD_REQUEST;
    // printf("%d", error_code);

    // struct sensor *s1 = malloc(sizeof(struct sensor));

    // (*s1).id = 1;

    // printf("%zu", 0x40000);

    // char d[] = "ABCDE";
    // memmove(d + 1, d, 4); // overlap → undefined

    // printf("String : %s\n", d);

    // memset(d, 0, 1);

    // printf("String : %s", d[3]);

    uint32_t current_bsrr = 0x00000020;

    // Toggle bit 5: if set, reset it; if clear, set it
    uint32_t changed = (current_bsrr & (1 << 5)) ? (1 << (5 + 16)) : (1 << 5);

    printf("current : 0x%08X\nChanged : 0x%08X\n", current_bsrr, changed);

    int (*add_func_ptr)(int, int) = add;
    printf("Function pointer : %p; Function address : %p\n", add_func_ptr, &add);

    printf("Calling function ptr : %d\n", add_func_ptr(2, 6));
    
    // 64 bit machine
    // 00 00 7f f7 04 f9 15 91
    
    // int of 5
    int *arr1 = (int *)malloc(sizeof(int) * 5);
    arr1[0] = 10;
    printf("Arr1 is %p, Adddress of Arr1 %p, Arr1 1st element is %d,\n", arr1, &arr1[0], arr1[0]);
    
    int arr2[5] = {0};
    printf("Arr2 is %p, Adddress of Arr1 %p, Arr2 1st element is %d,\n", arr2, &arr2[0] ,arr2[0]);
    arr2[5] = 42;

    int *arr3 = (int *)malloc(sizeof(int) * 5);
    arr3[0] = 10;
    printf("Arr3 is %p, Adddress of Arr3 %p, Arr3 1st element is %d,\n", arr3, &arr3[0], arr3[0]);
    
    printf("n & -n is %d", 24 & -24);


    int (*arr_ptr)[5] = &arr2;
    printf("Arr pts is %p, arr2 is %p\n",arr_ptr , arr2);
    printf("value at : Arr pts is %d, arr2 is %d\n",*((int *)arr_ptr + 5) , arr2[5]);

    uint8_t idx = 2;
    printf("Pointer arthmetic at 2nd Pos: %X\n", (REG + idx));


    return 0;
}