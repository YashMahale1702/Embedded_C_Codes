#define MIN(a, b) ((a) < (b) ? (a) : (b))

#include<stdio.h>
int main(){
    int a  = 3;
    int *p = &a;
    int least = MIN( (*p)++ ,7);
    printf("%d, values %d, %d\n", least, *p, 7);
}