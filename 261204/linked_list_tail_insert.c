#include<stdio.h>
#include<string.h>
#include<stdlib.h>

struct student{
    char name[10];
    struct student *next;
};
typedef struct student s;

int main(){
    s *head = NULL;
    s *tail = NULL;
    for(int i=0;i<3;i++){
        s *p = malloc(sizeof(s));
        if(p==NULL)return 1;
        char name[10];
        printf("Please enter your name!\n");
        scanf("%9s", name);
        strcpy(p->name, name);
        p->next = NULL;
        if(head==NULL){
            head = p;
        }
        else{
            tail->next = p;
        }
        tail = p;
    }

    s *a = head;
    while(a!=NULL){
        printf("name:%s\n", a->name);
        a = a->next;
    }

    while (head!=NULL){
        s *b = head->next;
        free(head);
        head = b;
    }
    return 0;
}