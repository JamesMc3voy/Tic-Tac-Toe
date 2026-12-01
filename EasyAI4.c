//4X4 Easy Mode
#include <stdio.h>
#include "EasyAI4.h"
#include "Board.h"
#include <stdlib.h>

// Returns 1 (X wins), 2 (O wins), 3 (draw), 4 (still going)
static int EvalBoard(const int b[16])
{
    static const int lines[10][4] = {
        {0,1,2,3},{4,5,6,7},{8,9,10,11},{12,13,14,15},      // possibe winning Outcomes
        {0,4,8,12},{1,5,9,13},{2,6,10,14},{3,7,11,15},
        {0,5,10,15},{3,6,9,12}

    };

    for (int i = 0; i < 10; i++)                         //Win Checker
    {
        int a = b[lines[i][0]];
        if (a != 0 && a == b[lines[i][1]] && a == b[lines[i][2]] && a == b[lines[i][3]])        // if a line is full
            return a;                                                                           //return 1 or 2. whoever place last one the game
    }
    for (int i = 0; i < 16; i++)
        if (b[i] == 0)
        return 4;                                      // Game still on

    return 3;                                         // Draw

}
static int EasyAI(const int board[16])
{
    int empty[16];
    int count = 0;                      // count is how many empty square there are
    for (int i = 0; i < 16; i++)
         if (board[i] == 0)                          // if square is empty
        {empty[count] = i;
            count++;                                // add 1 to count
        }
    // get a random number and devide it by the count and get the remainder.
    return count ? empty[rand() % count] : -1;
}   // -1 means all the squares are full


void EasyAI4(BoardSquares Buttons[], int n, int *turn)    // Calls funtion from .h
{
    if (n != 4 || *turn != 2) return;   // only works on 4x4 and if its the computers turn

    int b[16];
    for (int i = 0; i < 16; i++) b[i] = Buttons[i].state;

    if (EvalBoard(b) != 4) return;      // if game is over, stop

    int move = EasyAI(b);               //move = the function output
    if (move != -1)                     //if the board isnt full
    {
        Buttons[move].state = 2;        //draws a circle
        *turn = 1;                      // changes back to players turn
    }
}
