#include<stdio.h>
#include<windows.h>         // to refresh the screen
#include<stdbool.h>

#define ROWS 6
#define COLUMNS 7           // works up to 29
#define MINWINLENGTH 4


void printArray(char array[][COLUMNS]);
void printTitle(char p1, int p1wins, char p2, int p2wins, int gameNum);
void resetBoard(char array[][COLUMNS], int count[]);
void screenRef(char p1, int p1wins, char p2, int p2wins, int gameNum, char board[][COLUMNS]); // functionally refreshes the screen
bool checkWin(char board[][COLUMNS], int row, int col, char pm);

int main(void) {
    char board[ROWS][COLUMNS] = { ' ' };                         // board array
    int colcount[COLUMNS] = { 0 };                               // row availability array

    int p1wins = 0, p2wins = 0, replay = 0, gameNum = 1;         // counters
    int i = 0, end = ROWS * COLUMNS;                             // i is the turn counter
    int row, col;                                                // variables for row and columns positions
    char p1 = 'X', p2 = 'O', pm;                                 // variables for determining which players turn it is
    resetBoard(board, colcount);                                 // resets board and row availability
    printTitle(p1, p1wins, p2, p2wins, gameNum);                 // print title, scoreboard, inputs
    printArray(board);                                           // prints the board

    for (i = 0; i < end; i++) {
        if (i % 2 == 0) {                                             // check turn
            pm = p1;
        }
        else {
            pm = p2;
        }
        // figuring out where to place player's symbols. player chooses x (column), program calculates y (row) to mimic gravity
        printf("%c's turn\nEnter column number: ", pm);                    // prompt user to enter number

        if (scanf_s("%d", &col) != 1 || col < 1 || col > 9) {              // ensure valid inputs
            if (col != 1) {
                while (getchar() != '\n');
            }
            printf("Invalid input\n");
            i--;                                                            // cancels out the i++ at the end of every loop.
            continue;
        }
        if (col == COLUMNS + 2) {                                           // end program when 9 entered
            system("cls");
            break;
        }

        if (col == COLUMNS + 1) {                                           // restart current match when 8 entered 
            resetBoard(board, colcount);                                        // reset the board and col count array
            screenRef(p1, p1wins, p2, p2wins, gameNum, board);                  // refresh screen 
            i = -1;                                                             // reset turn counter 
            continue;                                                           // goes back to the top of loop
        }

        row = colcount[--col];                                              // 1. decrease col by 1 because rows and columns and 0-5 and 0-6 respectively. 2. row = the y value (row) of the coordinate

        if (row >= ROWS) {                                                  // if the row surpasses 6 user must choose a different input
            printf("column %d full. try different column\n", col + 1);      
            i--;
            continue;
        }

        board[row][col] = pm;                                      // place piece in array position
        colcount[col]++;                                           // increase column height value to place next piece entered in selected column (5=top, 0=bottom)

        screenRef(p1, p1wins, p2, p2wins, gameNum, board);

        if (checkWin(board, row, col, pm) || i == end - 1) {       // is the game over
            if (checkWin(board, row, col, pm)) {                   // if some wins...
                if (pm == p1)                                      // add to that player's win counter
                    p1wins++;
                else
                    p2wins++;
                screenRef(p1, p1wins, p2, p2wins, gameNum, board);
                printf("%c wins\n\n", pm);                         // print winner
            }
            else {                                                 // if no one won, then draw
                printf("\ndraw\n\n");
            }

            gameNum++;                                             // add to game number value
            printf("play again?\n 1 - yes\n 0 - no\n");            // prompt user to play again or not

            while (scanf_s("%d", &replay) != 1 || (replay != 1 && replay != 0)) { // ensure valid character
                puts("enter 1 or 0");
                while (getchar() != '\n');
            }

            if (replay) {                                           // if player enters 1, start next match
                i = -1  ;
                resetBoard(board, colcount);
                screenRef(p1, p1wins, p2, p2wins, gameNum, board);
                continue;
            }
            else break;                                               // or else end program
        }

    }
    printf("Gave Over\n\nFinal Score:\n%c: %d\n%c: %d\n\n", p1, p1wins, p2, p2wins);
    system("pause");
}

void resetBoard(char array[][COLUMNS], int count[]) {
    for (int ro = 0; ro < ROWS; ro++) {                  // resets all characters in board array to a PERIOD or space, must change manually
        for (int col = 0; col < COLUMNS; col++) {
            array[ro][col] = ' ';
        }
    }
    for (int rrst = 0; rrst < COLUMNS; rrst++) {         // adjust all elements to the max row height
        count[rrst] = 0;
    }
}


void screenRef(char p1, int p1wins, char p2, int p2wins, int gameNum, char board[][COLUMNS]) {
    system("cls");
    printTitle(p1, p1wins, p2, p2wins, gameNum);
    printArray(board);
}

void printArray(char array[][COLUMNS]) {
    for (int ro = ROWS - 1; ro >= 0; ro--) {                  // prints UPGRADED visual of the board
        for (int col = 0; col < COLUMNS; col++) {
            printf("|_ _");
        }
        puts("|");
        for (int col = 0; col < COLUMNS; col++) {
            printf("| %-2c", array[ro][col]);
        }
        puts("|");

    }
    for (int col = 0; col < COLUMNS; col++) {
        printf("|___");
    }
    puts("|");
    for (int i = 1; i <= COLUMNS; i++) {
        printf("  %-2d", i);

    }
    puts("");
    puts("");
}

void printTitle(char p1, int p1win, char p2, int p2win, int gameNum) {
    printf(" |--------CONNECT 4--------| %c: %-5d%c: %d\n\n%39s\n%45s\nGAME %-24d%s\n\n", // prints title, allowed input and win counter
        p1, p1win, p2, p2win, "Moves: 1-7", "Restart match: 8", gameNum, "End program: 9");
}

bool checkWin(char board[][COLUMNS], int row, int col, char pm) {  // check for win
    int xy[4][2] = {                                          // angle to check per iteration; vertical
                     { 0, 1 },                                // vertical
                     { 1, 0 },                                // horizontal
                     { 1, 1 },                                // upward slope
                     { 1, -1} };                              // downward slope
    int lineLen = 0, r = 0;                                   // lineLen is length of line; r represents number of steps in a given direction from location of player's piece
    for (int d = 0; d < 4; d++) {                             // check all 4 angles for 4 in a row
        lineLen = 1;                                          // resets length to 1 after per line it checks

        for (int dir = -1; dir <= 1; dir += 2) {              // 1st iteration checks one direction, 2nd checks the opposite to form entire line
            r = 1;                                            // reset step counter to 1 per every direction change

            while (row + r * xy[d][1] * dir >= 0 &&           // repeat while [piece 1 step away] == [player piece] && is within bounds
                row + r * xy[d][1] * dir < ROWS &&
                col + r * xy[d][0] * dir >= 0 &&
                col + r * xy[d][0] * dir < COLUMNS &&
                board[row + r * xy[d][1] * dir][col + r * xy[d][0] * dir] == pm) {
                lineLen++;                                     // increase length of line variable by 1
                r++;                                           // increment step counter to check the next spot over next iteration
            }
        }
        if (lineLen >= MINWINLENGTH) {                         // for every angle checked, if length is 4 or more, return true, immediately ending the function
            return true;
        }
    }
    return false;                                              // if length never equals 4 or more return false
}
