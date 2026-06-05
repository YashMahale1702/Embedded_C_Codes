#include<stdio.h>
#include<stdint.h>

#define MY_SIZEOF(type) ((size_t)((char *)(&type + 1) - (char *)(&type)))

typedef union {
    uint16_t data;
    uint8_t check;
}Endian_t;

int main(){

    //  to check Endianess
    Endian_t end1 = { .data = 0x0001};

    if(end1.check == 1){
        printf("Little Endian\n");
    }else{
        printf("Big Endian\n");
    }

    // or 
    uint16_t test_var = 0x1234;

    if(((char)(test_var)) == 0x34){
        printf("Little Endian\n");
    }else{
        printf("Big Endian\n");
    }
    

    // check sizeof
    int x;
    printf("%zu, %p %p\n", MY_SIZEOF(x), &x + 1, &x);  

    return 0;
}