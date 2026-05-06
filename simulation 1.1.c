#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define ROWS 6
#define COLUMNS 7
#define MINWINLENGTH 4
#define TOTAL_GAMES 10000

/* FUNCTION PROTOTYPES */
void resetBoard(char board[][COLUMNS], int count[]);
bool checkWin(char board[][COLUMNS], int row, int col, char pm, int array[]);

int main(void)
{
    srand((unsigned)time(NULL));

    int p1wins = 0;
    int p2wins = 0;
    int draws = 0;
    int angle[4] = { 0 };


    for (int game = 0; game < TOTAL_GAMES; game++)
    {
        char board[ROWS][COLUMNS];
        int colcount[COLUMNS] = { 0 };
        bool pturn = true;
        bool gameOver = false;

        resetBoard(board, colcount);

        for (int moves = 0; moves < ROWS * COLUMNS && !gameOver; moves++)
        {
            char pm = pturn ? 'X' : 'O';

            int col;
            do {
                col = rand() % COLUMNS;
            } while (colcount[col] >= ROWS);

            int row = colcount[col];
            board[row][col] = pm;
            colcount[col]++;

            if (checkWin(board, row, col, pm, angle))
            {
                if (pm == 'X')
                    p1wins++;
                else
                    p2wins++;

                gameOver = true;
            }
            else if (moves == ROWS * COLUMNS - 1)
            {
                draws++;
                gameOver = true;
            }

            pturn = !pturn;
        }
    }

    printf("RESULTS AFTER %d GAMES\n", TOTAL_GAMES);
    printf("Player X Wins: %d\n", p1wins);
    printf("Player O Wins: %d\n", p2wins);
    printf("Draws: %d\n", draws);
    printf("Vertical wins( | ): %d\n", angle[0]);
    printf("Horizontal wins( - ): %d\n", angle[1]);
    printf("Upwards slope wins( / ): %d\n", angle[2]);
    printf("Downwards slope wins( \\ ): %d\n", angle[3]);
}

void resetBoard(char board[][COLUMNS], int count[])
{
    for (int r = 0; r < ROWS; r++)
        for (int c = 0; c < COLUMNS; c++)
            board[r][c] = ' ';

    for (int i = 0; i < COLUMNS; i++)
        count[i] = 0;
}

bool checkWin(char board[][COLUMNS], int row, int col, char pm, int array[])
{
    int xy[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int d = 0; d < 4; d++)
    {
        int lineLen = 1;

        for (int dir = -1; dir <= 1; dir += 2)
        {
            int r = 1;
            while (row + r * xy[d][1] * dir >= 0 &&
                row + r * xy[d][1] * dir < ROWS &&
                col + r * xy[d][0] * dir >= 0 &&
                col + r * xy[d][0] * dir < COLUMNS &&
                board[row + r * xy[d][1] * dir]
                [col + r * xy[d][0] * dir] == pm)
            {
                lineLen++;
                r++;
            }
        }
        if (lineLen >= MINWINLENGTH) {
            array[d]++;
            return true;
        }
    }
    return false;
}