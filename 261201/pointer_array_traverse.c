#include<stdio.h>

int main(){
    int a[5] = {10,20,30,40,50};
    int *pArr[5] = {&a[0],&a[1],&a[2],&a[3],&a[4]};
    int **p = pArr;
    for(int i=0;i<5;i++){
        printf("%d\t", *(*(p+i)));
    }
    return 0;
}