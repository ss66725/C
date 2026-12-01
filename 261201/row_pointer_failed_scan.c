#include<stdio.h>
#include<stdlib.h>
int *search(int arr[][4], int n);

int main(){
    int score[][4] = {{6,6,6,6},{5,7,8,6},{6,7,9,10},{4,5,7,6}};
    int n;
    printf("Please enter the number you want to find\n");
    scanf("%d", &n);
    if(n<0||n>3){
        printf("Invalid value!");
        return 0;
    }
    int *p = search(score, n);
    int count = 0;
    int c[4];
    for(int i=0;i<4;i++){
        printf("%d\t", *(p+i));
        if(*(p+i)<6){
            c[count] = *(p+i);
            count++;
        }
    }
    printf("\n");
    if(count){
        printf("The failed scores are below\n");
        for(int i=0;i<count;i++){
            printf("%d\t", c[i]);
        }
    }
    return 0;
}

int *search(int arr[][4], int n){
    return *(arr + n);
}
