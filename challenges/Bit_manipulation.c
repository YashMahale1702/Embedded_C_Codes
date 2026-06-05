#include<stdio.h>
#include<stdint.h>


// completed : 1, 3, 4, 5, 6, 7, 8, 10, 11, 14,  


void reverse_bits(uint8_t n);
void count_set_bits(uint8_t n);
int8_t isPowerOfTwo(uint8_t n);
void swap_using_bitwise(uint8_t a, uint8_t b);
uint32_t multiply_by_9_using_bitwise(uint32_t n);
void Big_Little_Endian(uint32_t n);
uint8_t swap_Nibbles_of_byte(uint8_t n);
void addAtPos(uint64_t x, uint8_t y, uint8_t z);
uint32_t reverseMSB16bits(uint32_t data);
void RightMostSetBit(uint32_t data);
uint8_t swap_nibbles_8(uint8_t data);
uint16_t swap_nibbles_16(uint16_t data);
uint32_t Big_Little_Endian_1_line(uint32_t data);

int main(){
    // 1. Reverse bits
    reverse_bits(12);

    count_set_bits(7);

    int n = 16;
    uint8_t res = isPowerOfTwo(n);
    res ? printf("%d is power of 2\n", n) : printf("%d is not power of 2\n", n);
    
    n = 17;
    res = isPowerOfTwo(n);
    res ? printf("%d is power of 2\n", n) : printf("%d is not power of 2\n", n);

    // swap using xor
    swap_using_bitwise(3, 5);

    printf("%d after multiplication is %d\n", 5, multiply_by_9_using_bitwise(5));

    // 
    Big_Little_Endian(0x11223344);

    // swap nibbles
    printf("Byte %x after swapping %x\n", 0xF0, swap_Nibbles_of_byte(0xF0));

    // bit field in a struct
    struct bit_field{
        unsigned char a : 5;
        unsigned char b : 2;
        unsigned char c : 1;
    };
    struct bit_field new_struct = {.a = 31,};
    printf("Size of Bit field struct is %d, %d\n", sizeof(new_struct), new_struct.a);

    // int *arr1 = {10};
    // int arr2[1] = {10};

    // printf("%d, %d\n", arr1[0], arr2[0]);

    addAtPos(0x1234567812345678, 0x11, 8);

    reverseMSB16bits(0x12345678);

    RightMostSetBit(0x129574);

    printf("Nibbles of data before %x; After swapping %x\n", 0x12, swap_nibbles_8(0x12));
    printf("Nibbles of data before %x; After swapping %x\n", 0x1234, swap_nibbles_16(0x1234));

    printf("Big Endian to Littl Endian before %x; After %x\n", 0x12345678, Big_Little_Endian_1_line(0x12345678));

    printf("%d\n",sizeof(uint64_t *));
}

void reverse_bits(uint8_t n){
    printf("Before reverse : %d\n", n);
    
    uint8_t res = 0;

    for(uint8_t i = 0; i < ((sizeof(n)) * 8); i++){
        res = res << 1; // make space
        res = res | (n & 0x01); // get the right most bit from n and add it to res
        n = n >> 1; // delete the used bit  
    }

    printf("After reverse : %d\n", res);
}

void count_set_bits(uint8_t n){
    uint8_t count = 0;

    while(n!=0){
        // clear the rightmost bit and inc count
        n = (n & (n-1));
        count++;
    }

    printf("count of set bits is %d\n", count);
}

int8_t isPowerOfTwo(uint8_t n){
    // this should contain exactly one bit set

    n = (n & (n-1)); // this clears the right bit
    return n == 0 ? 1 : 0;
}

void swap_using_bitwise(uint8_t a, uint8_t b){
    printf("Before swapping a=%d, b=%d\n", a,b);
    a  = a ^ b;
    b  = a ^ b;
    a  = a ^ b;
    printf("After swapping a=%d, b=%d\n", a,b);
}

uint32_t multiply_by_9_using_bitwise(uint32_t n){
    return (n << 3) + n; // n << 3 = n * 8; so n(8 + 1)
}

void Big_Little_Endian(uint32_t n){
    printf("Before reverse : %x\n", n);
    
    uint32_t res = 0;
    uint32_t mask = 0xFF; // Extract one byte at a time
    
    for(uint8_t i = 0; i < (sizeof(n)); i++){
        res = res << 8; // Make space for next byte
        res = res | (n & mask); // Extract rightmost byte and add to result
        n = n >> 8; // Shift to next byte
    }

    printf("After reverse : %x\n", res);
}


uint8_t swap_Nibbles_of_byte(uint8_t n){
    // get the 7th and 3rd bit
    uint8_t bit7 = (n >> 7) & 1;
    uint8_t bit3 = (n >> 3) & 1;

    // clear bit 7 & 3
    uint8_t mask = (1 << 7) | (1 << 3);
    n = n & ~mask;

    // set the new bits by swapping the 3-7 & 7-3
    uint8_t combined = (bit7 << 3) | (bit3 << 7);
    n = n | combined;

    return n;
}

void addAtPos(uint64_t x, uint8_t y, uint8_t z){
    uint64_t mask = ((1UL << 8) - 1) << z;
    
    // clear the bits of that part
    x = x & ~(mask);

    // set the bits
    uint64_t temp  = (uint64_t)y << z;
    x = x | (temp);

    printf("0x%llx\n", x);
}

uint32_t reverseMSB16bits(uint32_t data){
    uint32_t mask = 0xFFFF0000; // mask for last 16bits or 2 bytes

    uint16_t last16Bits = (uint32_t)(data & mask) >> 16;
    
    // now reverse
    uint16_t res = 0;
    for(uint8_t i = 0; i < 16; i++){
        res = res << 1;
        res = res | (last16Bits & 0x1);
        last16Bits = last16Bits >> 1;
    }
    printf("0x%lx\n", res);

    // now clear and add it back at MSB
    data = data & ~(mask);
    data = data | ((uint32_t)res << 16);

    printf("0x%lx\n", data);
}


uint32_t swap_even_odd_bits(uint32_t n) {
    uint32_t even = n & 0x55555555u; // bits at positions 0,2,4,... (even indices)
    uint32_t odd  = n & 0xAAAAAAAAu; // bits at positions 1,3,5,... (odd indices)
    return (even << 1) | (odd >> 1);
}


void RightMostSetBit(uint32_t data){
    uint32_t res = data & -data;
    printf("Rightmost set bit is 0x%x\n", res);
}

uint8_t swap_nibbles_8(uint8_t data){
    return ((data & 0xF0) >> 4) | ((data &0x0F) <<4);
}

uint16_t swap_nibbles_16(uint16_t data){
    return ((data & 0xF0) >> 4) | ((data &0x0F) <<4) | ((data & 0xF000) >> 4) | ((data & 0x0F00) << 4);
}

uint32_t Big_Little_Endian_1_line(uint32_t data){
    return ((data & 0xFF000000) >> 24) | ((data & 0x00FF0000) >> 8) | ((data & 0x0000FF00) << 8) | ((data & 0x000000FF) << 24);
}