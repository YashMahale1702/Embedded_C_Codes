#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*
 * MEDIUM TO ADVANCED POINTER QUESTIONS
 * Covers: Pointer arithmetic, double pointers, function pointers, memory management
 */

// ============= MEDIUM LEVEL =============

// Q1: Reverse an array using pointers
void reverseArray(int *arr, int n) {
    int *start = arr;
    int *end = arr + n - 1;
    
    while (start < end) {
        int temp = *start;
        *start = *end;
        *end = temp;
        start++;
        end--;
    }
}

// Q2: Find the sum of array using pointer arithmetic
int sumArray(int *arr, int n) {
    int sum = 0;
    int *ptr = arr;
    int *end = arr + n;
    
    while (ptr < end) {
        sum += *ptr++;
    }
    return sum;
}

// Q3: Swap two pointers
void swapPointers(int **p1, int **p2) {
    int *temp = *p1;
    *p1 = *p2;
    *p2 = temp;
}

// Q4: Find max and min using single function (using pointers)
void findMinMax(int *arr, int n, int *min, int *max) {
    *min = *max = arr[0];
    
    for (int i = 1; i < n; i++) {
        if (arr[i] < *min) *min = arr[i];
        if (arr[i] > *max) *max = arr[i];
    }
}

// Q5: Dynamically allocate 2D array
int** create2DArray(int rows, int cols) {
    int **arr = (int **)malloc(rows * sizeof(int *));
    
    for (int i = 0; i < rows; i++) {
        arr[i] = (int *)malloc(cols * sizeof(int));
    }
    
    return arr;
}

// Q5b: Free 2D array
void free2DArray(int **arr, int rows) {
    for (int i = 0; i < rows; i++) {
        free(arr[i]);
    }
    free(arr);
}

// Q6: String length using pointers (without strlen)
int stringLength(const char *str) {
    const char *ptr = str;
    while (*ptr) ptr++;
    return ptr - str;
}

int StringLengthCustom(const char *str){
    const char *p = str;
    while(*p != '\0'){
       p++;
    }
    // str is start and p is at end
    printf("Address of p %p, address of str %p\n", p, str);
    return p - str;
}

// Q7: String copy using pointers (without strcpy)
void stringCopy(char *dest, const char *src) {
    while ((*dest++ = *src++));
}

// Q8: Compare two strings using pointers (without strcmp)
int stringCompare(const char *s1, const char *s2) {
    while (*s1 && (*s1 == *s2)) {
        s1++;
        s2++;
    }
    return *(unsigned char *)s1 - *(unsigned char *)s2;
}

// Q9: Remove duplicates from sorted array using pointers
int removeDuplicates(int *arr, int n) {
    if (n <= 1) return n;
    
    int *slow = arr;
    int *fast = arr + 1;
    
    while (fast < arr + n) {
        if (*slow != *fast) {
            slow++;
            *slow = *fast;
        }
        fast++;
    }
    
    return (slow - arr) + 1;
}

// Q10: Find difference between two pointers
void pointerArithmetic() {
    int arr[5] = {10, 20, 30, 40, 50};
    int *p1 = &arr[1];
    int *p2 = &arr[4];
    
    printf("Difference: %ld elements\n", p2 - p1);
    printf("Byte difference: %ld bytes\n", (char *)p2 - (char *)p1);
}

// ============= ADVANCED LEVEL =============

// Q11: Function pointer - sorting with custom comparator
int ascending(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

int descending(const void *a, const void *b) {
    return (*(int *)b - *(int *)a);
}

void sortArray(int *arr, int n, int (*compare)(const void *, const void *)) {
    qsort(arr, n, sizeof(int), compare);
}

// Q12: Array of function pointers - calculator
int add(int a, int b) { return a + b; }
int subtract(int a, int b) { return a - b; }
int multiply(int a, int b) { return a * b; }
int divide(int a, int b) { return b != 0 ? a / b : 0; }

void calculatorDemo() {
    int (*operations[4])(int, int) = {add, subtract, multiply, divide};
    char *op_names[] = {"Add", "Subtract", "Multiply", "Divide"};
    
    int a = 20, b = 5;
    for (int i = 0; i < 4; i++) {
        printf("%s(%d, %d) = %d\n", op_names[i], a, b, operations[i](a, b));
    }
}

// Q13: Pointer to pointer - modify string in function
void allocateAndFill(char **str, const char *content) {
    *str = (char *)malloc(strlen(content) + 1);
    strcpy(*str, content);
}

// Q14: Generic swap using void pointers
void genericSwap(void *a, void *b, size_t size) {
    unsigned char *p1 = (unsigned char *)a;
    unsigned char *p2 = (unsigned char *)b;
    unsigned char temp;
    
    for (size_t i = 0; i < size; i++) {
        temp = p1[i];
        p1[i] = p2[i];
        p2[i] = temp;
    }
}

// Q15: Reverse a string using two pointers
void reverseString(char *str) {
    if (!str) return;
    
    char *start = str;
    char *end = str + strlen(str) - 1;
    
    while (start < end) {
        char temp = *start;
        *start++ = *end;
        *end-- = temp;
    }
}

// Q16: Pointer to array vs array of pointers
void arrayPointerDemo() {
    // Array of pointers
    char *arr_of_ptrs[] = {"Hello", "World", "C", "Programming"};
    
    // Pointer to array
    int arr[5] = {1, 2, 3, 4, 5};
    int (*ptr_to_arr)[5] = &arr;
    
    printf("Array of pointers:\n");
    for (int i = 0; i < 4; i++) {
        printf("%s ", arr_of_ptrs[i]);
    }
    
    printf("\n\nPointer to array:\n");
    for (int i = 0; i < 5; i++) {
        printf("%d ", (*ptr_to_arr)[i]);
    }
    printf("\n");
}

// Q17: Triple pointer - 3D array allocation
int*** create3DArray(int x, int y, int z) {
    int ***arr = (int ***)malloc(x * sizeof(int **));
    
    for (int i = 0; i < x; i++) {
        arr[i] = (int **)malloc(y * sizeof(int *));
        for (int j = 0; j < y; j++) {
            arr[i][j] = (int *)malloc(z * sizeof(int));
        }
    }
    
    return arr;
}

// Q18: Const pointers - different variations
void constPointerDemo() {
    int x = 10, y = 20;
    
    // Pointer to constant data
    const int *ptr1 = &x;
    // *ptr1 = 20;  // Error: cannot modify data
    ptr1 = &y;      // OK: can change pointer
    
    // Constant pointer to data
    int *const ptr2 = &x;
    *ptr2 = 30;     // OK: can modify data
    // ptr2 = &y;   // Error: cannot change pointer
    
    // Constant pointer to constant data
    const int *const ptr3 = &x;
    // *ptr3 = 40;  // Error: cannot modify data
    // ptr3 = &y;   // Error: cannot change pointer
    
    printf("Const pointer variations demonstrated\n");
}

// Q19: Dangling pointer prevention
int* safeMalloc(size_t size) {
    int *ptr = (int *)malloc(size);
    if (ptr == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    return ptr;
}

void safeFree(int **ptr) {
    if (ptr && *ptr) {
        free(*ptr);
        *ptr = NULL;  // Prevent dangling pointer
    }
}

// Q20: Circular linked list - finding loop
typedef struct Node {
    int data;
    struct Node *next;
} Node;

int hasLoop(Node *head) {
    Node *slow = head;
    Node *fast = head;
    
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        
        if (slow == fast) {
            return 1;  // Loop detected
        }
    }
    
    return 0;  // No loop
}

// Q21: Find the nth node from end using two pointers
Node* nthFromEnd(Node *head, int n) {
    Node *fast = head;
    Node *slow = head;
    
    // Move fast pointer n steps ahead
    for (int i = 0; i < n; i++) {
        if (fast == NULL) return NULL;
        fast = fast->next;
    }
    
    // Move both pointers together
    while (fast != NULL) {
        slow = slow->next;
        fast = fast->next;
    }
    
    return slow;
}

// Q22: Memory leak detection pattern
typedef struct {
    void *address;
    size_t size;
    int allocated;
} MemoryBlock;

#define MAX_BLOCKS 100
MemoryBlock memory_tracker[MAX_BLOCKS];
int block_count = 0;

void* tracked_malloc(size_t size) {
    void *ptr = malloc(size);
    if (ptr && block_count < MAX_BLOCKS) {
        memory_tracker[block_count].address = ptr;
        memory_tracker[block_count].size = size;
        memory_tracker[block_count].allocated = 1;
        block_count++;
    }
    return ptr;
}

void tracked_free(void *ptr) {
    for (int i = 0; i < block_count; i++) {
        if (memory_tracker[i].address == ptr) {
            memory_tracker[i].allocated = 0;
            free(ptr);
            return;
        }
    }
}

void reportLeaks() {
    printf("Memory leak report:\n");
    int leaks = 0;
    for (int i = 0; i < block_count; i++) {
        if (memory_tracker[i].allocated) {
            printf("Leak: %zu bytes at %p\n", 
                   memory_tracker[i].size, 
                   memory_tracker[i].address);
            leaks++;
        }
    }
    printf("Total leaks: %d\n", leaks);
}

// ============= MAIN FUNCTION =============

int main() {
    printf("=== POINTER PRACTICE QUESTIONS ===\n\n");
    
    // Test Q1: Reverse array
    int arr1[] = {1, 2, 3, 4, 5};
    printf("Q1: Original array: ");
    for (int i = 0; i < 5; i++) printf("%d ", arr1[i]);
    reverseArray(arr1, 5);
    printf("\n    Reversed array: ");
    for (int i = 0; i < 5; i++) printf("%d ", arr1[i]);
    printf("\n\n");
    
    // Test Q2: Sum array
    int arr2[] = {10, 20, 30, 40, 50};
    printf("Q2: Sum of array: %d\n\n", sumArray(arr2, 5));
    
    // Test Q3: Swap pointers
    int x = 100, y = 200;
    int *p1 = &x, *p2 = &y;
    printf("Q3: Before swap: *p1=%d, *p2=%d\n", *p1, *p2);
    swapPointers(&p1, &p2);
    printf("    After swap: *p1=%d, *p2=%d\n\n", *p1, *p2);
    
    // Test Q4: Min/Max
    int arr3[] = {5, 2, 8, 1, 9};
    int min, max;
    findMinMax(arr3, 5, &min, &max);
    printf("Q4: Min=%d, Max=%d\n\n", min, max);
    
    // Test Q6-Q8: String operations
    char str1[] = "Hello";
    printf("Q6: String length of '%s': %d\n\n", str1, StringLengthCustom(str1));
    
    char str2[20];
    stringCopy(str2, "World");
    printf("Q7: Copied string: %s\n\n", str2);
    
    printf("Q8: Compare 'abc' and 'abc': %d\n", stringCompare("abc", "abc"));
    printf("    Compare 'abc' and 'abd': %d\n\n", stringCompare("abc", "abd"));

    pointerArithmetic();
    
    // Test Q11: Function pointers for sorting
    int arr4[] = {5, 2, 8, 1, 9};
    printf("Q11: Original: ");
    for (int i = 0; i < 5; i++) printf("%d ", arr4[i]);
    
    sortArray(arr4, 5, ascending);
    printf("\n     Ascending: ");
    for (int i = 0; i < 5; i++) printf("%d ", arr4[i]);
    
    sortArray(arr4, 5, descending);
    printf("\n     Descending: ");
    for (int i = 0; i < 5; i++) printf("%d ", arr4[i]);
    printf("\n\n");
    
    // Test Q12: Calculator with function pointers
    printf("Q12: Calculator demo:\n");
    calculatorDemo();
    printf("\n");
    
    // Test Q13: Double pointer
    char *dynamic_str = NULL;
    allocateAndFill(&dynamic_str, "Dynamic String");
    printf("Q13: Allocated string: %s\n", dynamic_str);
    free(dynamic_str);
    printf("\n");
    
    // Test Q14: Generic swap
    int a = 10, b = 20;
    printf("Q14: Before swap: a=%d, b=%d\n", a, b);
    genericSwap(&a, &b, sizeof(int));
    printf("     After swap: a=%d, b=%d\n\n", a, b);
    
    // Test Q15: Reverse string
    char str3[] = "Pointers";
    printf("Q15: Original: %s\n", str3);
    reverseString(str3);
    printf("     Reversed: %s\n\n", str3);
    
    // Test Q16: Array vs pointer
    printf("Q16: ");
    arrayPointerDemo();
    printf("\n");
    
    return 0;
}
