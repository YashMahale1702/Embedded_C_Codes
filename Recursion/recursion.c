#include<stdio.h>
#include<stdlib.h>
#include<string.h>

void print_values_1_n(int n);
void print_values_n_1(int n);
int factorial(int n);
void sum_array(int *arr, int n);
int sum_of_digits(int n);
void reverse_string(char *str, int start, int end);
int exponent(int n, int m);
int taylor_series(int x, int n);
void taylor_series_loops(int x, int n);
void taylor_series_tail_recursion(int x, int n);
int fibonacci(int n);

static int sum = 0;
static int s = 1;

int main(){
    int n = 5;
    char str[] = "Hello world";

    // 1. print 1 -> n
    print_values_1_n(n);
    printf("\n");
    
    // 2. print n -> 1
    print_values_n_1(n);
    printf("\n");
    
    // 3. factorial
    printf("factorial for %d is %d\n",n, factorial(n));


    // 4. Sum of the array
    int arr[5] = {1,4,6,3,9};
    sum_array(arr, sizeof(arr)/sizeof(arr[0]));
    printf("Sum of the array is %d\n", sum);

    // 5. reverse a string
    reverse_string(str, 0 , strlen(str) - 1);
    printf("Reversed string %s\n", str);

    // 6. Sum of digits
    printf("Sum of digits %d\n", sum_of_digits(125));

    // 7. Exponent
    int m = 4;
    printf("Exponent is %d\n", exponent(n, m));

    // taylor series
    int x = 3;
    taylor_series_loops(x,n);
    printf("Taylor series : %d\nTaylor Series using loops %d\n", taylor_series(x,n),s);
    
    s = 1;
    taylor_series_tail_recursion(x,n);
    printf("Taylor Series using tail recursion converted %d\n",s);

    printf("Fibonacci series of %d is %d\n", 8, fibonacci(8));

}

void print_values_1_n(int n){
    if(n > 0){
        print_values_1_n(n-1);
        printf("%d ", n);
    }
}
    
void print_values_n_1(int n){
    if(n > 0){
        printf("%d ",n);
        print_values_1_n(n-1);
    }
}

int factorial(int n){
    if(n == 1) return 1;
    else return n * factorial(n-1);
}

void sum_array(int *arr, int n){   
    if(n > 0){
        sum += arr[n - 1];
        sum_array(arr, n-1); 
    }
}

int sum_of_digits(int n){
    if(n <= 1)  return n;
    else return ((n % 10) + sum_of_digits(n / 10));
}

void reverse_string(char *str, int start, int end) {
    if (start >= end) return;
    
    // Swap first and last
    char temp = str[start];
    str[start] = str[end];
    str[end] = temp;
    
    // Move inward
    reverse_string(str, start + 1, end - 1);
}

int exponent(int n, int m){

    // base case to terminate
    if(m == 1) return n;
    // recursive case
    else return (n * exponent(n, m-1));
}

int taylor_series(int x, int n){
    if(n == 0) return 1;
    else return taylor_series(x, n-1) * (1 + (x/n));
}

void taylor_series_loops(int x, int n){
    for(int i = n; i > 0 ; i--){
        s *= (1 + (x/i));
    }
}

void taylor_series_tail_recursion(int x, int n){
    if(n == 0) return;
    else{
        s *= (1 + (x/n));
        taylor_series_tail_recursion(x, n-1);
    }
}

int fibonacci(int n){
    if(n == 0 || n == 1){
        return n;
    }else{
        return fibonacci(n-1) + fibonacci(n-2);
    }
}