#include<stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
}Node;


Node *CreateNode(int data);
void Push(Node **top, int data);
int Pop(Node **top);
void Display(Node *top);

void Push(Node **const top, int data){
    // similar to InsertFirst
    Node *new_node =  CreateNode(data);
    if(*top == NULL){
        *top = new_node;
    }else{
        new_node->next = *top;
        *top = new_node;
    }
}

int Pop(Node **const top){
    // similar to DeleteFirst
    int data = -1;
    if(*top == NULL){
        // Silent when empty - caller will handle message
    }else if((*top)->next == NULL){
        Node *p = *top;
        data = p->data;
        *top = NULL;
        free(p);
    }else{
        Node *p = *top;
        data = p->data;
        *top = (*top)->next;
        free(p);
    }

    return data;
}

void Display(Node *top){
    if(top == NULL){
        printf("No elements in the Stack\n");
    }else{
        Node *p = top;
        printf("Stack elements starting from Top : ");
        while(p != NULL){
            printf("%d ",p->data);
            p = p->next;
        }
        printf("\n");
    }
}

Node *CreateNode(int data){
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;

    return new_node;
}

void EnQueue(Node **const top1, int data){
    // push it in first stack
    Push(top1, data);
}

void DeQueue(Node **top1, Node **top2){
    
    // Stack2 is empty, transfer from Stack1 to Stack2
    if(*top2 == NULL){
        if(*top1 == NULL){
            printf("Queue is Empty\n");
            return;
        }else{
            // Transfer all elements from stack1 to stack2
            int item;
            while(*top1 != NULL){
                item = Pop(top1);
                Push(top2, item);
            }
        }
    }
    
    // Now pop from stack2 (this is the front of queue)
    int deleted = Pop(top2);
    deleted != -1 ? printf("Deleted item from Queue is %d\n", deleted) : printf("Queue is Empty\n");
}

int main(){
    Node *top1 = NULL, *top2 = NULL;

    printf("=== Queue using 2 Stacks ===\n\n");
    
    printf("Enqueuing 10, 20, 30\n");
    EnQueue(&top1, 10);
    EnQueue(&top1, 20);
    EnQueue(&top1, 30);
    
    printf("\nStack1 (enqueue stack):\n");
    Display(top1);
    printf("Stack2 (dequeue stack):\n");
    Display(top2);
    
    printf("\nDequeuing...\n");
    DeQueue(&top1, &top2);  // Should delete 10 (FIFO)
    
    printf("\nStack1:\n");
    Display(top1);
    printf("Stack2:\n");
    Display(top2);
    
    printf("\nDequeuing again...\n");
    DeQueue(&top1, &top2);  // Should delete 20
    
    printf("\nEnqueuing 40, 50\n");
    EnQueue(&top1, 40);
    EnQueue(&top1, 50);
    
    printf("\nStack1:\n");
    Display(top1);
    printf("Stack2:\n");
    Display(top2);
    
    printf("\nDequeuing all remaining...\n");
    DeQueue(&top1, &top2);  // Should delete 30
    DeQueue(&top1, &top2);  // Should delete 40
    DeQueue(&top1, &top2);  // Should delete 50
    
    printf("\nTrying to dequeue from empty queue...\n");
    DeQueue(&top1, &top2);  // Should show "Queue is Empty"
    
    return 0;
}