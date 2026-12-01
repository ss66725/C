#include<stdio.h>
#include<stdlib.h>

int main(){
    int *p = NULL;
    int n;
    printf("Please enter the number you want to alloc\n");
    scanf("%d", &n);
    p = malloc(n*sizeof(int));
    if(p==NULL){
        printf("Invalid value!");
        return 1;
    }
    for(int i=0;i<n;i++){
        p[i] = 10;
    }
    printf("The elements of the dynamic array is\n");
    for(int i=0;i<n;i++){
        printf("%d\t", p[i]);
    }
    free(p);
    p = NULL;
    return 0;
}