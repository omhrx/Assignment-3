#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>


char board[3][3];
const char PLAYER = 'X';
const char COMPUTER = 'O';

// Function Prototypes
void resetBoard();
void printBoard(char *statusMsg); 
int checkFreeSpaces();
void playerMove();
void computerMove();
char checkWinner();

int main() {
    char winner = ' ';
    char response = ' ';
    
    srand(time(0));

    do {
        winner = ' ';
        response = ' ';
        resetBoard();

        while(winner == ' ' && checkFreeSpaces() != 0) {
            printBoard("Your Turn"); 

            playerMove();
            winner = checkWinner();
            if(winner != ' ' || checkFreeSpaces() == 0) break;

            printBoard("Computer Thinking...");
            
            computerMove();
            winner = checkWinner();
            if(winner != ' ' || checkFreeSpaces() == 0) break;
        }

        printBoard("GAME OVER"); // Final status

        if(winner == PLAYER) printf("\n >> RESULT: YOU WIN! \n");
        else if(winner == COMPUTER) printf("\n >> RESULT: YOU LOSE! \n");
        else printf("\n >> RESULT: DRAW! \n");

        printf("\n Play again? (Y/N): ");
        scanf(" %c", &response);
        response = toupper(response);

    } while (response == 'Y');

    printf("\n Exiting...\n");

    return 0;
}

void resetBoard() {
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            board[i][j] = ' ';
        }
    }
}

// THIS IS THE NEW UI FUNCTION
void printBoard(char *statusMsg) {
    system("cls"); 
    
    // The "App" Header
    printf("=========================\n");
    printf(" TIC-TAC-TOE [X vs O]\n");
    printf("=========================\n");

    // The Grid - Uses + and - to make a solid box look
    printf("\n      1   2   3\n");
    printf("    +---+---+---+\n");
    printf("  A | %c | %c | %c |\n", board[0][0], board[0][1], board[0][2]);
    printf("    +---+---+---+\n");
    printf("  B | %c | %c | %c |\n", board[1][0], board[1][1], board[1][2]);
    printf("    +---+---+---+\n");
    printf("  C | %c | %c | %c |\n", board[2][0], board[2][1], board[2][2]);
    printf("    +---+---+---+\n\n");

    // The Status Bar
    printf("[STATUS]: %s\n", statusMsg);
}

int checkFreeSpaces() {
    int freeSpaces = 0;
    for(int i = 0; i < 3; i++) {
        for(int j = 0; j < 3; j++) {
            if(board[i][j] == ' ') {
                freeSpaces++;
            }
        }
    }
    return freeSpaces;
}

void playerMove() {
    int x = -1, y = -1;
    char input[10];

    do {
        printf("[INPUT] > "); // Looks like a terminal command
        scanf("%s", input);

        char rowChar = toupper(input[0]);
        if (rowChar == 'A') x = 0;
        else if (rowChar == 'B') x = 1;
        else if (rowChar == 'C') x = 2;
        else x = -1;

        if (input[1] >= '1' && input[1] <= '3') {
            y = input[1] - '1';
        } else {
            y = -1;
        }

        if (x == -1 || y == -1) {
             printf(" >> Error: Use format A1, B2.\n");
        }
        else if(board[x][y] != ' ') {
            printf(" >> Error: Spot taken.\n");
        } else {
            board[x][y] = PLAYER;
            break; 
        }
    } while (1);
}

void computerMove() {
    int i, j;

    // 1. ATTACK
    for(i = 0; i < 3; i++) {
        for(j = 0; j < 3; j++) {
            if(board[i][j] == ' ') {
                board[i][j] = COMPUTER;
                if(checkWinner() == COMPUTER) return;
                board[i][j] = ' ';
            }
        }
    }

    // 2. DEFEND
    for(i = 0; i < 3; i++) {
        for(j = 0; j < 3; j++) {
            if(board[i][j] == ' ') {
                board[i][j] = PLAYER;
                if(checkWinner() == PLAYER) {
                    board[i][j] = COMPUTER;
                    return;
                }
                board[i][j] = ' ';
            }
        }
    }

    // 3. STRATEGY (Center)
    if(board[1][1] == ' ') {
        board[1][1] = COMPUTER;
        return;
    }

    // 4. RANDOM
    int x, y;
    if(checkFreeSpaces() > 0) {
        do {
            x = rand() % 3;
            y = rand() % 3;
        } while (board[x][y] != ' ');
        board[x][y] = COMPUTER;
    }
}

char checkWinner() {
    // Rows
    for(int i = 0; i < 3; i++) {
        if(board[i][0] == board[i][1] && board[i][0] == board[i][2] && board[i][0] != ' ') {
            return board[i][0];
        }
    }
    // Columns
    for(int i = 0; i < 3; i++) {
        if(board[0][i] == board[1][i] && board[0][i] == board[2][i] && board[0][i] != ' ') {
            return board[0][i];
        }
    }
    // Diagonals
    if(board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != ' ') {
        return board[0][0];
    }
    if(board[0][2] == board[1][1] && board[0][2] == board[2][0] && board[0][2] != ' ') {
        return board[0][2];
    }

    return ' ';
}