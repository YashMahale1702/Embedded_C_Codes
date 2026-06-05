#include<stdio.h>
#include<stdlib.h>


int main(){
    char *ptr;

    if ((ptr = (char *)malloc(0)) == NULL) {
        printf("Got a null pointer");
    }else {
        printf("Got a valid pointer, %p, %d", ptr, *ptr);
    }

    return 0;
}