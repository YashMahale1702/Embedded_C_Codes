#include<stdio.h>
#include<stdlib.h>

typedef struct Stack{
    int top;
    int size;
    int *elements;
} Stack;

void push(Stack *stack, int data);
void pop(Stack *stack);
int StackTop(Stack *stack);
int Peek(Stack *stack, int index);
void Display(Stack *stack);

int isEmpty(Stack *stack){
    return (stack->top == -1) ? 1 : 0;
}

int isFull(Stack *stack){
    return ( stack->top == ((stack->size) - 1) ) ? 1 : 0;
}

void push(Stack *stack, int data){
    // push if it not full
    if(!isFull(stack)){
        stack->top++;
        stack->elements[stack->top] = data;
        // *(stack->elements + stack->top) = data; //can also be written like this
        return; 
    }

    printf("Stack is Full\n");
}

void pop(Stack *stack){
    if(!isEmpty(stack)){
        printf("Deleted data is %d\n", stack->elements[stack->top]);
        stack->top--;
        return;
    }

    printf("Stack is Empty\n");
}

void Display(Stack *stack){
    if(!isEmpty(stack)){
        int temp_top = stack->top;
        printf("Values from stack Top : ");
        while(temp_top != 0){
            printf("%d ", stack->elements[temp_top]);
            temp_top--;
        }
        printf("%d \n", stack->elements[temp_top]);
    }
}

int StackTop(Stack *stack){
    return !isEmpty(stack) ? stack->elements[stack->top] : -1;
}

int main(){

    int stack_size = 5;
    Stack my_stack = {.top = -1, .size = stack_size, .elements = (int *)malloc(sizeof(int) * stack_size)};

    isEmpty(&my_stack) ? printf("Stack is Empty\n") : printf("Stack is not Empty\n");
    isFull(&my_stack) ? printf("Stack is Full\n") : printf("Stack is not Full\n");


    push(&my_stack, 10);
    push(&my_stack, 20);
    push(&my_stack, 30);

    Display(&my_stack);
    
    pop(&my_stack);
    
    Display(&my_stack);
    printf("Stack top element is %d\n", StackTop(&my_stack));

    // free
    free(my_stack.elements);

    return 0;
}