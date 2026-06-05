#include<stdio.h>
#include<stdint.h>



void process_data(uint8_t data, void (*fp)(uint8_t)){
    if(fp != NULL){
        fp((uint8_t)data);
    }
}

void callback_func(uint8_t data){
    printf("Callback function called with data %d\n", data);
}

int main(){
    process_data(10, callback_func);
}