#include <stdio.h>

char board[3][3];

void initializeBoard(void)
{
    int i, j;

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            board[i][j] = ' ';
        }
    }
}

void displayBoard(void)
{
    int i, j;

    printf("\n");

    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            printf(" %c ", board[i][j]);

            if (j < 2)
                printf("|");
        }

        printf("\n");

        if (i < 2)
            printf("---|---|---\n");
    }
}

int checkWinner(void)
{
    int i;

    /* Check rows and columns */
    for (i = 0; i < 3; i++)
    {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2] &&
            board[i][0] != ' ')
            return 1;

        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i] &&
            board[0][i] != ' ')
            return 1;
    }

    /* Check diagonals */
    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2] &&
        board[0][0] != ' ')
        return 1;

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0] &&
        board[0][2] != ' ')
        return 1;

    return 0;
}

int main(void)
{
    int row, col, moves = 0;
    char player = 'X';

    initializeBoard();

    printf("TIC-TAC-TOE GAME\n");
    printf("Enter row and column numbers from 1 to 3.\n");

    while (moves < 9)
    {
        displayBoard();

        printf("\nPlayer %c, enter row and column (1-3): ", player);

        if (scanf("%d %d", &row, &col) != 2)
        {
            printf("Invalid input. Please enter two numbers.\n");
            return 1;
        }

        if (row < 1 || row > 3 || col < 1 || col > 3)
        {
            printf("Invalid position! Try again.\n");
            continue;
        }

        if (board[row - 1][col - 1] != ' ')
        {
            printf("Position already occupied! Try again.\n");
            continue;
        }

        board[row - 1][col - 1] = player;
        moves++;

        if (checkWinner())
        {
            displayBoard();
            printf("\nPlayer %c wins!\n", player);
            return 0;
        }

        if (player == 'X')
            player = 'O';
        else
            player = 'X';
    }

    displayBoard();
    printf("\nGame Draw!\n");

    return 0;
}
