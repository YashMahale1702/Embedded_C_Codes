#include <stdio.h>
#include <stdint.h>

/*
 * MEDIUM TO ADVANCED BIT MANIPULATION QUESTIONS
 * Covers: Bitwise operators, bit tricks, optimization techniques
 */

// ============= MEDIUM LEVEL =============

// Q1: Check if a number is a power of 2
int isPowerOf2(int n) {
    // A power of 2 has exactly one bit set
    // n & (n-1) clears the lowest set bit
    return n > 0 && (n & (n - 1)) == 0;
}

// Q2: Count number of set bits (1s) in a number - Brian Kernighan's Algorithm
int countSetBits(int n) {
    int count = 0;
    while (n) {
        n &= (n - 1);  // Clear the lowest set bit
        count++;
    }
    return count;
}

// Q3: Swap two numbers without using a temporary variable
void swapWithoutTemp(int *a, int *b) {
    if (a != b) {  // Check to avoid issues when a and b point to same location
        *a = *a ^ *b;
        *b = *a ^ *b;
        *a = *a ^ *b;
    }
}

// Q4: Find the only non-repeating element (all others appear twice)
int findSingle(int arr[], int n) {
    int result = 0;
    for (int i = 0; i < n; i++) {
        result ^= arr[i];  // XOR cancels out pairs
    }
    return result;
}

// Q5: Check if nth bit is set
int isNthBitSet(int num, int n) {
    return (num & (1 << n)) != 0;
}

// Q6: Set the nth bit
int setNthBit(int num, int n) {
    return num | (1 << n);
}

// Q7: Clear the nth bit
int clearNthBit(int num, int n) {
    return num & ~(1 << n);
}

// Q8: Toggle the nth bit
int toggleNthBit(int num, int n) {
    return num ^ (1 << n);
}

// Q9: Get the rightmost set bit
// Example: n = 12 (binary: 1100)
//          -n uses two's complement: ~n + 1
//          ~12 = ...11110011, then +1 = ...11110100
//          12 & -12 = 1100 & ...11110100 = 0100 = 4
//          Result isolates only the rightmost 1 bit
int getRightmostSetBit(int n) {
    return n & -n;
}

// Visual explanation of getRightmostSetBit
void explainGetRightmostSetBit(int n) {
    printf("Original (n):        ");
    for(int i = 7; i >= 0; i--) printf("%d", (n >> i) & 1);
    printf(" = %d\n", n);
    
    printf("Invert (~n):         ");
    for(int i = 7; i >= 0; i--) printf("%d", ((~n) >> i) & 1);
    printf(" = %d\n", ~n);
    
    int neg_n = -n;
    printf("Add 1 (-n = ~n+1):   ");
    for(int i = 7; i >= 0; i--) printf("%d", (neg_n >> i) & 1);
    printf(" = %d\n", neg_n);
    
    int result = n & -n;
    printf("AND (n & -n):        ");
    for(int i = 7; i >= 0; i--) printf("%d", (result >> i) & 1);
    printf(" = %d\n", result);
    printf("                     ");
    for(int i = 7; i >= 0; i--) {
        if((result >> i) & 1) printf("^");
        else printf(" ");
    }
    printf("\n                     Rightmost bit isolated!\n");
}

// Q10: Clear all bits from LSB to ith bit
int clearBitsLSBtoI(int num, int i) {
    int pos = 0;
    return num & (~ (((1 << (i + 1)) - 1) << pos ));
}

// ============= ADVANCED LEVEL =============

// Q11: Find two non-repeating elements (all others appear twice)
void findTwoNonRepeating(int arr[], int n, int *x, int *y) {
    int xor_all = 0;
    
    // Get XOR of all elements
    for (int i = 0; i < n; i++) {
        xor_all ^= arr[i];
    }
    
    // Get rightmost set bit
    int rightmost_bit = xor_all & -xor_all;
    
    // Divide elements into two groups
    *x = 0, *y = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] & rightmost_bit) {
            *x ^= arr[i];
        } else {
            *y ^= arr[i];
        }
    }
}

// Q12: Reverse bits of a 32-bit integer
uint32_t reverseBits(uint32_t n) {
    uint32_t result = 0;
    for (int i = 0; i < 32; i++) {
        result <<= 1;           // Shift result left
        result |= (n & 1);      // Add the last bit of n
        n >>= 1;                // Shift n right
    }
    return result;
}

// Q13: Find position of the only set bit (return -1 if multiple bits set)
int findPositionOfSetBit(int n) {
    if (n == 0 || (n & (n - 1)) != 0) {
        return -1;  // No bit set or multiple bits set
    }
    
    int pos = 0;
    while ((n & 1) == 0) {
        n >>= 1;
        pos++;
    }
    return pos;
}

// Q14: Add two numbers without using + operator
int addWithoutPlus(int a, int b) {
    while (b != 0) {
        int carry = a & b;      // Calculate carry
        a = a ^ b;              // Sum without carry
        b = carry << 1;         // Shift carry by 1
    }
    return a;
}

// Q15: Multiply a number by 7 without using * operator
int multiplyBy7(int n) {
    return (n << 3) - n;  // 8n - n = 7n
}

// Q16: Check if two numbers have opposite signs
int haveOppositeSigns(int a, int b) {
    return (a ^ b) < 0;
}

// Q17: Find the element that appears odd number of times
int findOddOccurrence(int arr[], int n) {
    int result = 0;
    for (int i = 0; i < n; i++) {
        result ^= arr[i];
    }
    return result;
}

// Q18: Turn off the rightmost set bit
int turnOffRightmostBit(int n) {
    return n & (n - 1);
}

// Q19: Check if binary representation is palindrome
int isBinaryPalindrome(unsigned int n) {
    unsigned int reversed = 0;
    unsigned int temp = n;
    
    while (temp) {
        reversed = (reversed << 1) | (temp & 1);
        temp >>= 1;
    }
    
    return n == reversed;
}

// Q20: Find XOR of all elements from 1 to n
int xorFrom1ToN(int n) {
    // Pattern: 1, 1, 0, n, 1, n+1, 0, n, ...
    int mod = n % 4;
    if (mod == 0) return n;
    if (mod == 1) return 1;
    if (mod == 2) return n + 1;
    return 0;
}

// Q21: Isolate the rightmost 0 bit
int isolateRightmost0Bit(int n) {
    return ~n & (n + 1);
}

// Q22: Set all bits after the rightmost set bit
int setAllBitsAfterRightmost(int n) {
    return n | (n - 1);
}

// Q23: Check if a number is sparse (no two adjacent 1s)
int isSparse(int n) {
    return (n & (n << 1)) == 0;
}

// Q24: Find the next power of 2
unsigned int nextPowerOf2(unsigned int n) {
    n--;
    n |= n >> 1;
    n |= n >> 2;
    n |= n >> 4;
    n |= n >> 8;
    n |= n >> 16;
    return n + 1;
}

// Q25: Rotate bits left
unsigned int rotateLeft(unsigned int n, unsigned int d) {
    return (n << d) | (n >> (32 - d));
}

// Q26: Rotate bits right
unsigned int rotateRight(unsigned int n, unsigned int d) {
    return (n >> d) | (n << (32 - d));
}

// Helper function to print binary
void printBinary(unsigned int n) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (n >> i) & 1);
        if (i % 4 == 0) printf(" ");
    }
    printf("\n");
}

int main() {
    printf("=== BIT MANIPULATION PRACTICE ===\n\n");
    
    // Test Q1: Power of 2
    printf("Q1: Is 16 a power of 2? %s\n", isPowerOf2(16) ? "Yes" : "No");
    printf("    Is 18 a power of 2? %s\n\n", isPowerOf2(18) ? "Yes" : "No");
    
    // Test Q2: Count set bits
    printf("Q2: Number of set bits in 15 (1111): %d\n\n", countSetBits(15));
    
    // Test Q3: Swap without temp
    int a = 5, b = 7;
    printf("Q3: Before swap: a=%d, b=%d\n", a, b);
    swapWithoutTemp(&a, &b);
    printf("    After swap: a=%d, b=%d\n\n", a, b);
    
    // Test Q4: Find single element
    int arr1[] = {1, 2, 3, 2, 1};
    printf("Q4: Single element in {1,2,3,2,1}: %d\n\n", findSingle(arr1, 5));
    
    // Test Q8: Toggle bit
    printf("Q8: Toggle bit 2 in 5 (0101): %d (0001)\n\n", toggleNthBit(5, 2));
    
    // Test Q9: Get rightmost set bit with visual explanation
    printf("Q9: Get rightmost set bit:\n");
    explainGetRightmostSetBit(12);
    printf("\n");
    
    // Test Q11: Two non-repeating
    int arr2[] = {1, 2, 3, 2, 1, 4};
    int x, y;
    findTwoNonRepeating(arr2, 6, &x, &y);
    printf("Q11: Two non-repeating in {1,2,3,2,1,4}: %d and %d\n\n", x, y);
    
    // Test Q12: Reverse bits
    printf("Q12: Reverse bits of 1 (00000001):\n     ");
    printBinary(reverseBits(1));
    
    // Test Q14: Add without plus
    printf("Q14: 15 + 10 without + operator: %d\n\n", addWithoutPlus(15, 10));
    
    // Test Q15: Multiply by 7
    printf("Q15: 5 * 7 without * operator: %d\n\n", multiplyBy7(5));
    
    // Test Q24: Next power of 2
    printf("Q24: Next power of 2 after 20: %u\n\n", nextPowerOf2(20));
    
    // Test Q25: Rotate left
    printf("Q25: Rotate 8 (00001000) left by 2:\n     ");
    printBinary(rotateLeft(8, 2));
    
    return 0;
}
