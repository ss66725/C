#include <stdio.h>
#include <stdlib.h>

int max(int x, int y);
int min(int x, int y);

int main(){
    int a, b, c;
    int (*p)(int, int);
    printf("Please enter two integer!\n");
    scanf("%d %d", &a, &b);
    if(a==b){
        printf("These two numbers are equal!\n");
        return 0;
    }
    else{
        printf("Please enter the Mode you want to choose!\n");
        scanf("%d", &c);
        switch (c){
            case 1:
                p = max;
                break;
            case 2:
                p = min;
                break;
            default:
                p = NULL;
                printf("Invalid value!");
                return 1;
        }
        c = (*p)(a, b);
        printf("The answer is %d", c);
        return 0;
    }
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