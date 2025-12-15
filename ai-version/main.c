#include <stdio.h>
#include <limits.h>

#define PLAYER 'X'
#define AI '0'
#define EMPTY ' '

void printBoard (char board [3][3]) {
    printf("\n     0    1    2  \n");
    printf("  -----------------\n");
    for (int i=0; i<3; i++) {
        printf("%d |",i);
        for (int j=0; j<3; j++) {
            printf("  %c |",board[i][j]);
        }
        printf("\n  -----------------\n");
    }
   printf("\n");
}

char checkWinner (char board[3][3]) {
    for (int i=0; i<3; i++) {
        if (board[i][0]==board[i][1] && board[i][1]==board[i][2] && board[i][0] != EMPTY) return board[i][0];
        if (board[0][i]==board[1][i] && board[1][i]==board[2][i] && board[0][i] != EMPTY) return board[0][i];
    }
    if (board[0][0]==board[1][1] && board[1][1]==board[2][2] && board[0][0] != EMPTY) return board[0][0];
    if (board[0][2]==board[1][1] && board[1][1]==board[2][0] && board[0][2] != EMPTY) return board[0][2];

    return EMPTY;
}

int isMovesLeft (char board[3][3]) {
    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            if (board[i][j]==EMPTY) return 1;
        }
    }
    return 0;
}

int minimax (char board[3][3], int depth, int isMax, int alpha, int beta) {
    char winner =checkWinner(board);
    if (winner == AI) return 10-depth;
    if (winner == PLAYER) return depth-10;
    if (!isMovesLeft(board)) return 0;

    if (isMax) {
        int best = INT_MIN;
        for (int i=0; i<3; i++) {
            for (int j=0; j<3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = AI;
                    int value = minimax(board, depth+1, 0, alpha, beta);
                    board[i][j] = EMPTY;
                    best = (best > value) ? best : value;
                    alpha = (alpha > best) ? alpha : best;
                    if (beta <= alpha) {
                        break;
                    }
                }
            }

        }
        return best;
    } else {
        int best = INT_MAX;
        for (int i=0; i<3; i++) {
            for (int j=0; j<3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    int value = minimax(board, depth + 1, 1, alpha, beta);
                    board[i][j] = EMPTY;
                    best = (best < value) ? best : value;
                    beta = (beta < best) ? beta : best;
                    if (beta <= alpha) {
                        break;
                    }
                }
            }

        }
        return best;
    }
}

void findBestMove (char board[3][3], int *bestrow, int *bestcol) {
    int bestval = INT_MIN;
    *bestrow = -1;
    *bestcol = -1;

    for (int i=0; i<3; i++) {
        for (int j=0; j<3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = AI;
                int moveval = minimax(board, 0, 0, INT_MIN, INT_MAX);
                board[i][j] = EMPTY;

                if (moveval > bestval) {
                    *bestrow = i;
                    *bestcol = j;
                    bestval = moveval;
                }
            }
        }
    }
}

void playermove (char board[3][3], char symbol) {
    int row, col;
    while (1) {
        printf("Enter your move (row and column: 0 1 2):");
        if(scanf("%d %d",&row,&col) != 2) {
            printf("Invalid input! Enter two number.\n");
            while(getchar() != '\n');
            continue;
        }
        if (row < 0 || row > 2 || col < 0 || col > 2) {
            printf("Invalid move! row and column between 0 to 2.\n");
            continue;
        }
        if (board[row][col] != EMPTY) {
            printf("Cell alreadly occupied! choose another cell.\n");
            continue;
        }
        break;
    }
    board[row][col]=symbol;
}

void playGame (int mode) {
    char board [3][3]={{EMPTY,EMPTY,EMPTY},{EMPTY,EMPTY,EMPTY},{EMPTY,EMPTY,EMPTY}};
    printf("Tic Tac Toe Game\n");
    printBoard(board);

    while (1) {
        printf("Player X turn:\n");
        playermove(board,PLAYER);
        printBoard(board);
        if (checkWinner(board)==PLAYER) {
            printf("Player X wins!\n");
            break;
        }
        if (!isMovesLeft(board))
        {
            printf("It's draw!\n");
            break;
        }
        if (mode == 1) {
            printf("player 0's turn:\n");
            playermove(board,AI);
        } else {
            int bestrow, bestcol;
            findBestMove(board,&bestrow, &bestcol);
            board[bestrow][bestcol] = AI;
            printf("AI played at (%d %d)\n",bestrow,bestcol);
        }

        printBoard(board);

        if (checkWinner(board)==AI) {
            printf((mode == 1) ? "Player 0 wins!\n" : "AI wins! Better luck next time.\n");
            break;
        }
        if (!isMovesLeft(board))
        {
            printf("It's draw!\n");
            break;
        }


    }

}
int main ()  {
    int mode;
    printf("Choice Game Mode:\n");
    printf("1 - player vs player\n");
    printf("2 - player vs AI\n");
    printf("Enter your choice: ");
    scanf("%d",&mode);

    if (mode != 1 && mode != 2) {
        printf("Invalid choice! exiting...\n");
        return 0;
    }

    playGame(mode);
    return 0;
}
