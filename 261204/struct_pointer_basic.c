#include<stdio.h>
#include<string.h>

struct student{
    char name[10];
    int age;
    char gender[11];
};
typedef struct student s;

int main(){
    s s1;
    s *p;
    p = &s1;
    strcpy(s1.name, "sjdf");
    (*p).age = 9;
    strcpy(p->gender, "helicopter");
    printf("name:%s\nage:%d\ngender:%s\n", s1.name, (*p).age, p->gender);
    return 0;
}