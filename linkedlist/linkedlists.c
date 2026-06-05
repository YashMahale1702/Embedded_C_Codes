#include<stdio.h>
#include<stdlib.h>

typedef struct Node {
    int data;
    struct Node* next;
} Node;

Node* CreateNode(int data);

Node* InsertLast(Node* head, int data) {
    Node* new_node = CreateNode(data);

    // first node to be added
    if (head == NULL) {
        head = new_node;
    }
    else {
        // P pointer to the last Node
        Node* p = head;
        for (; p->next != NULL; p = p->next);
        p->next = new_node;
    }

    return head;
}

Node* InsertFirst(Node* head, int data) {
    Node* new_node = CreateNode(data);

    if (head == NULL) return new_node;
    else {
        new_node->next = head;
        head = new_node;
    }
    return head;
}

Node* DeleteLast(Node* head) {

    // if no element
    if (head == NULL) printf("List is empty");
    // if one Node
    else if (head->next == NULL) {
        printf("Deleted Node with data : %d\n", head->data);
        free(head);
        head = NULL;
    }
    else {
        Node* p = head;
        Node* q = NULL;
        for (; p->next != NULL; q = p, p = p->next);
        printf("Deleted Node with data : %d\n", p->data);
        free(p);
        q->next = NULL;
    }

    return head;
}

Node* DeleteFirst(Node* head) {

    // if no Node
    if (head == NULL) printf("List is empty");
    // if one or more Node
    else {
        Node* p = head;
        head = head->next;
        printf("Deleted Node with data : %d\n", p->data);
        free(p);
    }
    return head;
}

void Display(Node* head) {

    if(head == NULL) {
        printf("List is empty\n");
        return;
    }

    Node* p = head;
    printf("Displaying elements of the list : ");
    while (p != NULL) {
        printf("%d ", p->data);
        p = p->next;
    }
    printf("\n");
}

int CountNodes(Node* head) {
    Node* p = head;
    int count = 0;

    while (p != NULL) {
        count++;
        p = p->next;
    }

    return count;
}

int SumOfElements(Node* head) {
    Node* p = head;
    int sum = 0;

    while (p != NULL) {
        sum += p->data;
        p = p->next;
    }

    return sum;
}

int Search(Node* head, int key) {
    Node* p = head;

    while (p != NULL) {
        if (p->data == key) {
            return 1;
        }
        p = p->next;
    }

    return 0;
}

int MaxElement(Node* head) {
    Node* p = head;
    int max = INT_MIN;

    while (p != NULL) {
        if (p->data > max) max = p->data;
        p = p->next;
    }

    return max;
}

Node* Reverse(Node* head) {
    if (head == NULL || head->next == NULL) 
        printf("Reverse not possible as it is empty or contains only 1 element\n");
    else {
        Node* r = NULL, * q = head, * p = head->next;

        while (p != NULL) {
            q->next = r;

            r = q;
            q = p;
            p = p->next;
        }

        // last q pointer
        q->next = r;

        // new head is q pointer
        head = q;
    }

    return head;
}

int isLoop(Node *head){
    Node *slow = head, *fast = head;

    // if list is empty
    if(head == NULL) return 0;

    // do{
    //     slow = slow->next;
    //     fast = fast->next;
    //     fast = fast != NULL ? fast->next : fast;
    // }while((slow != NULL && fast != NULL) && slow != fast);
    
    // // p == q => loop detected
    // if(slow == fast) return 1;
    // else return 0;
    
    while(fast != NULL && fast->next != NULL){
        slow = slow->next;
        fast = fast->next->next;
        if(slow == fast){
            return 1;
        }
    }

    return 0;


}

void MiddleElement(Node *head){
    if(head == NULL) {
        printf("List is empty\n");
        return;
    }

    Node *slow = head, *fast = head;

    // Move fast pointer 2 steps, slow pointer 1 step
    while(fast != NULL && fast->next != NULL){
        slow = slow->next;
        fast = fast->next->next;
    }

    printf("Middle element is %d\n", slow->data);
} 

Node* CreateNode(int data) {
    Node* p = (Node*)malloc(sizeof(Node));
    p->data = data;
    p->next = NULL;
}

int main() {

    // Node *head = CreateNode(20);
    // Node *new_node = CreateNode(30);
    // // link head to new_node
    // head->next = new_node;


    Node* head = NULL;
    head = InsertLast(head, 10);
    head = InsertLast(head, 20);
    head = InsertLast(head, 30);
    head = InsertFirst(head, 5);
    head = InsertFirst(head, 50);
    
    Display(head);
    MiddleElement(head);
    isLoop(head) ? printf("Loop is detected\n") : printf("Loop is not detected\n");

    printf("Max elemennt is %d\n", MaxElement(head));
    printf("Sum of elements is %d\n", SumOfElements(head));
    printf("Count of elements is %d\n", CountNodes(head));

    Search(head, 30) ? printf("Element found\n") : printf("Element Not found\n");
    Search(head, 11) ? printf("Element found\n") : printf("Element Not found\n");

    // delete
    head = DeleteLast(head);
    head = DeleteFirst(head);
    Display(head);
    
    printf("Reverse operation -> \n");
    head = Reverse(head);
    Display(head);
    
    head = DeleteLast(head);
    head = DeleteFirst(head);
    Display(head);


    return 0;
}