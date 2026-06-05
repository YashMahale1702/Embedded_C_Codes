#include<stdio.h>
#include<stdlib.h>

typedef struct Node{
    int data;
    struct Node *next;
} Node;

Node *CreateNode(int data){
    
    Node *p = (Node *)malloc(sizeof(Node));
    p->data  = data;
    p->next = NULL;

    return p;
}

Node *InsertBefore(Node *head, int data){
    
    
    Node *new_node = CreateNode(data);

    // if list is empty
    if(head == NULL){
        new_node->next = new_node;
        head = new_node;
    }else{
        // if there is atleast one Node pointed by head

        // get a pointer to the Node before Head
        Node *p = head;
        for(; p->next != head; p=p->next);

        p->next = new_node;
        new_node->next = head;
    }

    return head;
}

Node *DeleteBefore(Node *head){
    if(head == NULL){
        printf("List is empty\n");
    }else if(head->next == head){
        printf("Deleted Node with data : %d\n",head->data);
        free(head);
        head = NULL;
    }else{
        Node *p = head, *q = NULL;
        for(;p->next != head; q = p, p=p->next);
        
        // delete p
        printf("Deleted Node with data : %d\n", p->data);
        free(p);

        q->next = head;
    }

    return head;
}

void Display(Node *head){
    Node *p = head;

    if(p == NULL){
        printf("List is empty");
        return;
    }

    printf("Elements of circular linked list : ");
    do{
        printf("%d ", p->data);
        p = p->next;
    }while(p->next != head);
    printf("%d\n", p->data);
}


int main(){

    Node *head = NULL;
    head = InsertBefore(head, 10);
    head = InsertBefore(head, 20);
    head = InsertBefore(head, 30);

    Display(head);

    head = DeleteBefore(head);
    head = DeleteBefore(head);
    head = DeleteBefore(head);
    head = DeleteBefore(head);

    return 0;
}