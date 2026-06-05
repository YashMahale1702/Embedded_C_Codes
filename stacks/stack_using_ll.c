#include<stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
}Node;


Node *CreateNode(int data);
void Push(Node **top, int data);
void Pop(Node **top);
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

void Pop(Node **const top){
    // similar to DeleteFirst
    if(*top == NULL){
        printf("Stack is empty, can't Pop\n");
    }else if((*top)->next == NULL){
        Node *p = *top;
        printf("Poped item : %d\n", p->data);
        *top = NULL;
        free(p);
    }else{
        Node *p = *top;
        printf("Poped item : %d\n", p->data);
        *top = (*top)->next;
        free(p);
    }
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

int main(){
    Node *top = NULL;

    Display(top);
    Push(&top, 10);
    Push(&top, 20);
    Push(&top, 30);
    
    Display(top);
    
    Push(&top, 50);
    Display(top);
    
    Pop(&top);
    Pop(&top);
    Pop(&top);
    Pop(&top);
    Display(top);

    return 0;
}