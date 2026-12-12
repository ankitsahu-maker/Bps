#include <stdio.h>

char board[9] = {'1','2','3','4','5','6','7','8','9'};

void printBoard(void) {
    printf("\n");
    for (int i = 0; i < 9; i += 3) {
        printf(" %c | %c | %c \n", board[i], board[i+1], board[i+2]);
        if (i < 6) printf("---+---+---\n");
    }
    printf("\n");
}

int checkWin(void) {
    int w[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };
    for (int i = 0; i < 8; i++)
        if (board[w[i][0]] == board[w[i][1]] &&
            board[w[i][1]] == board[w[i][2]])
            return 1;
    return 0;
}

int main(void) {
    char player = 'X';
    int move, turns = 0;

    while (1) {
        printBoard();
        printf("Player %c, enter position (1-9): ", player);

        int r = scanf("%d", &move);
        if (r == EOF) {
            printf("\nInput closed. Exiting.\n");
            return 1;
        }
        if (r != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Invalid input. Try again.\n");
            continue;
        }

        if (move < 1 || move > 9 || board[move-1] == 'X' || board[move-1] == 'O') {
            printf("Invalid move. Try again.\n");
            continue;
        }

        board[move-1] = player;
        turns++;

        if (checkWin()) {
            printBoard();
            printf("Player %c wins!\n", player);
            break;
        }
        if (turns == 9) {
            printBoard();
            printf("It's a draw!\n");
            break;
        }

        player = (player == 'X') ? 'O' : 'X';
    }
    return 0;
}
