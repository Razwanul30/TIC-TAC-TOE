#include <stdio.h>
char board [3][3];

void initializetion () {
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            board [i] [j]=' ';
        }
    }
}

void display () {
    printf("\n");
    for (int i=0; i<3; i++) {
        printf("%c  | %c | %c",board[i][0],board[i][1],board[i][2]);
        if (i<2) {
            printf("\n---|---|---\n");
        }
    }
    printf("\n");
}

char winnercheck () {

    for (int i=0; i<3; i++) {
        if ( board[i][0]==board[i][1] && board[i][1]==board[i][2] && board[i][0]!=' ') {
            return board[i][0];
        }

        if ( board[0][i]==board[1][i] && board[1][i]==board[2][i] && board[0][i]!=' ') {
            return board[0][i];
        }
    }

    if ( board[0][0]==board[1][1] && board[1][1]==board[2][2] && board[0][0]!=' ') {
        return board[0][0];
    }  

    if ( board[0][2]==board[1][1] && board[1][1]==board[2][0] && board[0][2]!=' ') {
        return board[0][2];
    }  
    return ' ';
}

int isboardful () {
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            if (board[i][j]==' ') {
                return 0;
            }
        }
    }
    return 1;
}

void playermove (char player) {
    int row,col;
    while (1)
    {
        printf("Player %c ,Enter row (1-3) and column (1-3): ",player);
        scanf("%d %d",&row,&col);
        row--; col--;
        if (row >= 0 && row < 3 && col >= 0 && col <3 && board[row][col]){
            board[row][col]=player;
                break;
        }
        else {
            printf("invalid move! Try Again.\n");
        }  
    }
}

int main () {
    char winner=' ';
    char currentplayer='X';
    initializetion();
    while (winner ==' ' && !isboardful()) 
    {
        display();
        playermove(currentplayer);
        winner=winnercheck();
        currentplayer = (currentplayer == 'X') ? 'O' : 'X';
    
    }

    display();
    if (winner!=' ') {
        printf("congratulations! player %c win!\n",winner);
        }
        else {
            printf("It's draw.\n");
        }
    return 0;
}