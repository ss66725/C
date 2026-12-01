#include<stdio.h>
int max(int x, int y);
int min(int x, int y);
int sum(int x, int y);

int main(){
    int (*p)(int, int);
    int a, b;
    printf("Please enter two number!\n");
    scanf("%d %d", &a, &b);
    p = max;
    printf("The max number is :%d\n", (*p)(a, b));
    p = min;
    printf("The min number is :%d\n", (*p)(a, b));
    p = sum;
    printf("The summary of these numbers is :%d\n", (*p)(a, b));
}

int max(int x, int y){
    if(x>y){
        return x;
    }
    else{
        return y;
    }
}

int min(int x, int y){
    if(x<y){
        return x;
    }
    else{
        return y;
    }
}

int sum(int x, int y){
    return x+y;
}