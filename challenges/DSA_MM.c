#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>

// completed : 16 (linked list, stacks, queues), 17 (circular queu using array), 23, 24, 24, 26, 27, 

#define MAX(a, b) ((a > b) ? (a) : (b))
#define MIN(a, b) ((a < b) ? (a) : (b))

uint8_t count_zeros_int(uint32_t n){
    uint8_t count = 0;
    while(n != 0){
        n = n & (n-1);
        count++;
    }

    return 32 - count;
}

uint32_t reverse_integer(uint32_t n){
    uint32_t rev = 0;
    uint8_t d;
    while (n != 0)
    {
        d = n % 10;
        rev = rev * 10 + d;
        n = n / 10;
    }

    return rev;
}

uint8_t isPalindrome_integer(uint32_t n){
    uint32_t reversed = reverse_integer(n);
    
    return reversed == n ? 1 : 0;
}

int _strlen(const char *str){
    int count = 0;
    
    for(int i = 0 ; str[i] != '\0'; i++) {count++;}

    return count;
}

int main(){

    // count of zeros in integer
    printf("Count of zeros %d\n", count_zeros_int(7)); // 3 ones so 29 zeros in 32 bits

    // reverse 
    printf("%d After reverse %d\n", 125, reverse_integer(125));

    // palindrome
    uint32_t n = 121;
    isPalindrome_integer(n) ? printf("%d is Palindrome\n",n) : printf("%d is not Palindrome\n",n);

    // using macros
    printf("Max of 2 numbers, %d & %d is %d\n", 10, 15, MAX(10, 15));
    
    printf("Min of 2 numbers, %d & %d is %d\n", 10, 15, MIN(10, 15));

    char *str = "Something";
    printf("String length of '%s' is %d\n", str, _strlen(str));
}