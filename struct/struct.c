#include <stdio.h>
#include <stdlib.h>

struct Person {
    int id;
    int age;
};

int main() {
    // Pointer to structure - use ARROW (->)
    struct Person *ptr;
    struct Person person1;
    
    ptr = &person1;
    
    ptr->id = 101;                 // Use -> for pointer
    ptr->age = 25;
    
    // This is equivalent to:
    (*ptr).id = 101;               // Dereference first, then use .
    (*ptr).age = 25;
    
    printf("ID: %d\nID: %d\ndata: %08x", ptr->id, person1.id, *ptr);
    
    return 0;
}