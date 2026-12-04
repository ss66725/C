#include<stdio.h>
#include<math.h>
#include<stdlib.h>

struct student{
int number;
char name[20];
int chinese_score;
int english_score;
int math_score;
int science_score;
int total_score;
};
typedef struct student s;

void load();
void save();
void mode0();
void mode1();
void mode2();
void mode3();
void mode4();
void mode5();
void mode6();

#define MAX 100
s list[MAX];
int count = 0;
int mode;

int main(){
    load();
    while(1){
        printf("Welcome to the student management system!\n");
        printf("0 break \n");
        printf("1 input \n");
        printf("2 change \n");
        printf("3 delete \n");
        printf("4 total_sort \n");
        printf("5 chinese_sort \n");
        printf("6 chinese_top \n");
        if(scanf("%d", &mode)!=1)break;
        if(mode==0)break;
        switch (mode){
            case 1 : mode1();break;
            case 2 : mode2();break;
            case 3 : mode3();break;
            case 4 : mode4();break;
            case 5 : mode5();break;
            case 6 : mode6();break;
            default :printf("Invalid value!\n");break;
        }
    }
    save();
}
void load(){
        FILE *fp = fopen("student.text", "r");
        if(fp==NULL)return;
        count = 0;
        while(count<MAX&&fscanf(fp, "%d %s %d %d %d %d %d",  
        &list[count].number,
        list[count].name,
        &list[count].chinese_score,
        &list[count].english_score,
        &list[count].math_score,
        &list[count].science_score,
        &list[count].total_score)==7)count++;
        fclose(fp);
}
void save(){
    FILE *fp = fopen("student.text", "w");
    if(fp==NULL)return;
    for(int i=0;i<count;i++){
        fprintf(fp, "%d %s %d %d %d %d %d\n",
        list[i].number,
        list[i].name,
        list[i].chinese_score,
        list[i].english_score,
        list[i].math_score,
        list[i].science_score,
        list[i].total_score);
    }
    fclose(fp);
}
void mode0(){
    printf("exit successfully!\n");
}
void mode1(){
    printf("How many student do you want to add?\n");
    int n;
    scanf("%d", &n);
    if(n<=0||count+n>MAX){
        printf("Invalid value!\n");
        return;
    }
    printf("Please enter the student's information\n");
    for(int i=0;i<n;i++,count++){
        scanf("%d %s %d %d %d %d",        
        &list[count].number,
        list[count].name,
        &list[count].chinese_score,
        &list[count].english_score,
        &list[count].math_score,
        &list[count].science_score
        ); 
        list[count].total_score =
        list[count].chinese_score +
        list[count].english_score +
        list[count].math_score    +
        list[count].science_score;
    }
    save();
    printf("Enter successfully!\n");
}
void mode2(){
    int number;
    int found = -1;
    printf("Which number do you want to edit?\n");
    if(scanf("%d", &number)!=1)return;
    for(int i=0;i<count;i++){
        if(list[i].number==number){
            found = i;
            break;
        }
    }
    if(found==-1){
        printf("Nothing!\n");
        return;
    }
    else{
        printf("Please enter the student's information\n");
        scanf("%d %s %d %d %d %d",        
        &list[found].number,
        list[found].name,
        &list[found].chinese_score,
        &list[found].english_score,
        &list[found].math_score,
        &list[found].science_score);
        list[found].total_score =
        list[found].chinese_score +
        list[found].english_score +
        list[found].math_score    +
        list[found].science_score;
    }
    save();
    printf("Changed successfully!\n");
}
void mode3(){
    int number;
    int found = -1;
    printf("Which number you want to delete?\n");
    if(scanf("%d", &number)!=1)return;
    for(int i=0;i<count;i++){
        if(list[i].number==number){
            found = i;
            break;
        }
    }
    if(found==-1){
        printf("Nothing!\n");
        return;
    }
    else{
        count--;
        for(int i=found;i<count;i++){
            list[i] = list[i+1];
        }
        save();
        printf("Delete successfully!\n");  
    }
}
void mode4(){
    s list1[count];
    for(int i=0;i<count;i++)list1[i]=list[i];
    for(int i=0;i<count-1;i++){
        for(int j=0;j<count-1-i;j++){
            if(list1[j].total_score<list1[j+1].total_score){
                s temp;
                temp = list1[j];
                list1[j] = list1[j+1];
                list1[j+1] = temp;
            }
        }
    }
    for(int i=0;i<count;i++){
        printf("%d %d %s %d %d %d %d\n",
        list1[i].total_score,
        list1[i].number,
        list1[i].name,
        list1[i].chinese_score,
        list1[i].english_score,
        list1[i].math_score,
        list1[i].science_score);
    }
printf("Total sort successfully!");
}
void mode5(){
    s list2[count];
    int fit = 0;
    for(int i=0;i<count;i++){
        if(list[i].chinese_score >= 120){
            list2[fit] = list[i];
            fit++;
        }
    }
    for(int i=0;i<fit-1;i++){
        for(int j=0;j<fit-1-i;j++){
            if(list2[j].chinese_score<list2[j+1].chinese_score){
                s temp;
                temp = list2[j];
                list2[j] = list2[j+1];
                list2[j+1] = temp;
            }
        }
    }
    for(int i=0;i<fit;i++){
        printf("%d %d %s %d %d %d %d\n",
        list2[i].chinese_score,
        list2[i].number,
        list2[i].name,
        list2[i].english_score,
        list2[i].math_score,
        list2[i].science_score,
        list2[i].total_score);
    }
}
void mode6(){
    s list3[count];
    int fit = 0;
    for(int i=0;i<count;i++){
        if(list[i].chinese_score >= 120){
            list3[fit] = list[i];
            fit++;
        }
    }
    for(int i=0;i<fit-1;i++){
        for(int j=0;j<fit-1-i;j++){
            if(list3[j].total_score<list3[j+1].total_score){
                s temp;
                temp = list3[j];
                list3[j] = list3[j+1];
                list3[j+1] = temp;
            }
        }
    }
    for(int i=0;i<fit;i++){
        printf("%d %d %s %d %d %d %d\n",
        list3[i].total_score,
        list3[i].number,
        list3[i].name,
        list3[i].chinese_score,
        list3[i].english_score,
        list3[i].math_score,
        list3[i].science_score);
    }
}