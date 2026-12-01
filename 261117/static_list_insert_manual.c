#include<stdio.h>

struct student{
    char name[20];
    int age;
    struct student *next;
};

int main(){
    struct student s1 = {"arctan", 4, NULL};
    struct student s2 = {"arcsin", 2, NULL};
    struct student s3 = {"arccos", 6, NULL};

    s1.next = &s2;
    s2.next = &s3;
    s3.next = NULL;

    struct student *p = &s1;
    while(p != NULL){
        printf("%s %d\n", p->name, p->age);
        p = p->next;
    }
    printf("\n");

    struct student s4 = {"arctanh", 8, NULL};

    s4.next = &s3;
    s2.next = &s4;

    p = &s1;
    while(p != NULL){
        printf("%s %d\n", p->name, p->age);
        p = p->next;
    }

    return 0;
}