#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int check_win(int b[3][3]);

int main(void) {
    int a[3][3];
    for (int n = 0; n < 3; n++) {
        for (int m = 0; m < 3; m++) {
            a[n][m] = (n + 1) * 10 + m + 1;
        }
    }
    int asw = 0;
    int i, j, winner;
    int c;
    printf("Press 1 to start\n");
    while(1){
        if(scanf("%d", &asw)!=1){
            printf("Invalid value. Please enter again!\n");
            int c;
            while((c=getchar())!='\n'&&c!=EOF){}
            continue;
        }
        break;
    }
    int move = 0;
    while (asw) {
        printf("player1 where do you wanna go?\n");
        while (1) {
            if (scanf("%d %d", &i, &j)!=2){
                printf("Invalid value. Please enter again!\n");
                while((c=getchar())!='\n'&&c!=EOF){}
                continue;    
            }
            if (i < 0 || i > 2 || j < 0 || j > 2) { printf("Out of range!\n"); continue; }
            if (a[i][j] == 0 || a[i][j] == 1) { printf("Occupied!\n"); continue; }
            break;
        }
        a[i][j] = 0;
        for (int n = 0; n < 3; n++) {
            for (int m = 0; m < 3; m++) {
                printf("%d\t", a[n][m]);
            }
            printf("\n");
        }
        move++;
        winner = check_win(a);
        if (winner != -1) {
            printf("The winner is %d\n", winner);
            break;
        }
        if (move == 9) {
            printf("There is no winner!\n");
            break;
        }

        printf("player2 where do you wanna go?\n");
        while (1) {
            if (scanf("%d %d", &i, &j)!=2){
                printf("Invalid value. Please enter again!\n");
                while((c=getchar())!='\n'&&c!=EOF){}
                continue;    
            }
            if (i < 0 || i > 2 || j < 0 || j > 2) { printf("Out of range!\n"); continue; }
            if (a[i][j] == 0 || a[i][j] == 1) { printf("Occupied!\n"); continue; }
            break;
        }
        a[i][j] = 1;
        for (int n = 0; n < 3; n++) {
            for (int m = 0; m < 3; m++) {
                printf("%d\t", a[n][m]);
            }
            printf("\n");
        }
        move++;
        winner = check_win(a);
        if (winner != -1) {
            printf("The winner is %d\n", winner);
            break;
        }
    }
    return 0;
}

int check_win(int b[3][3]) {
    for (int n = 0; n < 3; n++) {
        if (b[0][n] == b[1][n] && b[0][n] == b[2][n]) return b[0][n];
        if (b[n][0] == b[n][1] && b[n][0] == b[n][2]) return b[n][0];
    }
    if (b[0][0] == b[1][1] && b[0][0] == b[2][2]) return b[0][0];
    if (b[0][2] == b[1][1] && b[0][2] == b[2][0]) return b[0][2];
    return -1;
}

