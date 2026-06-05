#include<stdio.h>

#define MAX_TASKS 10

typedef struct {
    void (*func_ptr)(void *arg);
    void *arg;
}Task_t;

Task_t tasks_lists[MAX_TASKS]; // if 10, 0 - 9
int task_count = 0;

void addTask(void (*fp)(void *), void *arg);
void Task_1(void *arg);
void Task_2(void *arg);
void delay(int count);
void RunScheduler();

int main(){

    int arr[] = {1, 2, 3};
    int x = 1;

    // first init the tasks, add it to the list
    printf("Adding Tasks\n");
    addTask(Task_1, &x);
    addTask(Task_2, arr);

    // run the scheduler
    RunScheduler();
}
 
void RunScheduler(){
    while(1){
        for(int i = 0; i < task_count; i++){
            tasks_lists[i].func_ptr(tasks_lists[i].arg);
        } 
    }
}

void addTask(void (*fp)(void *), void *arg){
    // add the task pointer to the tasks list array and inc task_count
    if(task_count + 1 > MAX_TASKS){
        printf("Task List is Full\n");
    }else{
        tasks_lists[task_count].func_ptr = fp;
        tasks_lists[task_count].arg = arg;
        task_count++;
    }
}

void Task_1(void *arg){
    int *value = NULL;
    // arg is Not NULL
    if(arg){
        value = (int *)arg;
        // pointer to get the value if required
    }
    printf("Task 1 Running (with pointer to Arg %p) --- \n", value);
}

void Task_2(void *arg){

    int *value = NULL;
    // arg is Not NULL
    if(arg){
        value = (int *)arg;
        // pointer to get the value if required
    }
    printf("Task 2 Running (with pointer to Arg %p) --- \n", value);

    delay(10000000);
}

void delay(int count){
    while(count --);
}