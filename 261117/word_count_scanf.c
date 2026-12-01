#include <stdio.h>

int main(){
    char arr[128] = {0};
    int num = 0;
    int i = 0;
    int in_word = 0;
    printf("Please enter a sentense:\n");
    scanf("%127[^\n]", arr);
    while(arr[i] != '\0'){
        if(arr[i] != ' ' && !in_word){
            in_word = 1;
            num++;
        }
        else if(arr[i] == ' '){
            in_word = 0;
        }
        i++;
    }
    printf("There are %d words in this sentense.", num);
    return 0;
}
