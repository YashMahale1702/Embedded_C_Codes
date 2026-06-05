#include<stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
}Node;

Node *CreateNode(int data);

int isEmpty(Node *front, Node *rear){
    return front == NULL ? 1 : 0;
}

void Display(Node *front, Node *rear){
    if(!isEmpty(front, rear)){
        Node *p = front;
        
        printf("Elements of the Queue : ");
        for(; p != rear; p=p->next){
            printf("%d ", p->data);
        }
        // p is at rear, print it's data and exit
        printf("%d\n", p->data);
        
    }else{
        printf("Queue is Empty\n");
    }
}

void EnQueue(Node **front, Node **rear, int data){
    // Insert From rear
    Node *new_node = CreateNode(data);

    // if no node
    if(*rear == NULL){
        *front = *rear = new_node;
    }else{
        (*rear)->next = new_node;
        (*rear) = new_node;
    }
}

void DeQueue(Node **front, Node **rear){
    // Delete from First
    
    if(isEmpty(*front, *rear)){
        printf("Queue is Empty, can't Delete\n");
    }else if(*front == *rear && *front != NULL){
        Node *p = *front;
        printf("Deleted item is %d\n", p->data);
        *front = *rear = NULL;
        free(p);
    }else{
        Node *p = *front;
        (*front) = (*front)->next;
        printf("Deleted item is %d\n", p->data);
        free(p);
    }
}

Node *CreateNode(int data){
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->data = data;
    new_node->next = NULL;
    return new_node;
}

int main(){
    Node *front = NULL, *rear = NULL;
    
    EnQueue(&front, &rear, 10);
    EnQueue(&front, &rear, 20);
    EnQueue(&front, &rear, 30);
    EnQueue(&front, &rear, 40);
    EnQueue(&front, &rear, 50);
    Display(front, rear);

    DeQueue(&front, &rear);
    DeQueue(&front, &rear);
    Display(front, rear);
    
    DeQueue(&front, &rear);
    DeQueue(&front, &rear);
    DeQueue(&front, &rear);
    Display(front, rear);
    
    DeQueue(&front, &rear);

    return 0;
}