#include<stdio.h>
#include<stdlib.h>


typedef struct Queue
{
    int front;
    int rear;
    int size;
    int *items;
}Queue;

int isFull(Queue *q){
    return (((q->rear) + 1) % (q->size)) == (q->front) ? 1 : 0;
}

int isEmpty(Queue *q){
    return q->front == q->rear ? 1 : 0;
}

void Enqueue(Queue *q, int data){
    // check if not full
    if(!isFull(q)){
        // inc rear and add
        q->rear = (q->rear + 1) % (q->size);
        q->items[q->rear] = data;
    }else{
        printf("Queue is Full\n");
    }
}

int Dequeue(Queue *q){
    int x = -1;
    if(!isEmpty(q)){    
        // inc front and del
        q->front = (q->front + 1) % (q->size);
        x = q->items[q->front];
        printf("Dequeued element %d\n", x);
    }else{
        printf("Queue is Empty\n");
    }

    return x;
}

void display(Queue *q){
    if(isEmpty(q)){
        printf("Queue is Empty\n");
    }else{
        int front = q->front;
        const int rear = q->rear;
        
        while(front != rear){
            front = (front + 1) % q->size; 
            printf("%d ", q->items[front]);
        }
        printf("\n");
    }
}

int main(){
    // init queue
    Queue q = {.front = 0, .rear = 0, .size= 5, .items = (int *)malloc(sizeof(int) * q.size)};

    Enqueue(&q, 10);
    Enqueue(&q, 20);
    Enqueue(&q, 30);
    Enqueue(&q, 40);
    Enqueue(&q, 50);
    
    display(&q);
    
    Dequeue(&q);
    Enqueue(&q, 50);
    
    display(&q);

    // Elements in a circualr fashion stored in the items arr
    printf("Display the Items without Circular : \n");
    for(int i=0;i<5;i++){
        printf("%d ", q.items[i]);
    }

    return 0;
}