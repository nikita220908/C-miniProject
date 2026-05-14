#include <stdio.h>

char board[3][3];
char currentPlayer = 'X';

// Function to initialize the board
void initializeBoard() {
    char ch = '1';

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ch++;
        }
    }
}

// Function to display the board
void displayBoard() {
    printf("\n");

    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c ", board[i][0], board[i][1], board[i][2]);

        if (i != 2) {
            printf("\n---|---|---\n");
        }
    }

    printf("\n\n");
}

// Function to check winner
int checkWinner() {

    // Rows and Columns
    for (int i = 0; i < 3; i++) {

        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2]) {
            return 1;
        }

        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i]) {
            return 1;
        }
    }

    // Diagonals
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2]) {
        return 1;
    }

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0]) {
        return 1;
    }

    return 0;
}

// Function to check draw
int checkDraw() {

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (board[i][j] != 'X' &&
                board[i][j] != 'O') {
                return 0;
            }
        }
    }

    return 1;
}

// Function to make move
void makeMove() {
    int choice;
    int row, col;

    printf("Player %c, enter position (1-9): ", currentPlayer);
    scanf("%d", &choice);

    row = (choice - 1) / 3;
    col = (choice - 1) % 3;

    // Check valid move
    if (choice < 1 || choice > 9 ||
        board[row][col] == 'X' ||
        board[row][col] == 'O') {

        printf("Invalid move! Try again.\n");
        makeMove();
        return;
    }

    board[row][col] = currentPlayer;
}

// Main function
int main() {

    int gameOver = 0;

    initializeBoard();

    printf("=================================\n");
    printf("        TIC TAC TOE GAME\n");
    printf("=================================\n");

    while (!gameOver) {

        displayBoard();

        makeMove();

        if (checkWinner()) {

            displayBoard();

            printf("Player %c Wins! 🎉\n", currentPlayer);
            gameOver = 1;
        }
        else if (checkDraw()) {

            displayBoard();

            printf("Game Draw!\n");
            gameOver = 1;
        }
        else {

            // Switch player
            if (currentPlayer == 'X') {
                currentPlayer = 'O';
            }
            else {
                currentPlayer = 'X';
            }
        }
    }

    return 0;
}