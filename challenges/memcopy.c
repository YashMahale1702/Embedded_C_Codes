#include <stdio.h>
#include <stdint.h>
#include <string.h>

void my_memcopy(uint8_t *dest, uint8_t *source, uint8_t length){
    for(int i = 0; i < length; i++){
        *(dest + i) = *(source + i);
    }
}

int main(){
    uint8_t data1[] = {10, 20, 30};
    uint8_t data2[5];
    memset(data2, 0, sizeof(data2));

    //
    my_memcopy(data2, data1, sizeof(data1));

    printf("My data : \n");
    for(int i = 0; i < 5; i++){
        printf("%d ", data2[i]);
    }
}