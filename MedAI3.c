// 3x3 Medium Mode
#include <stdio.h>
#include "MedAI3.h"
#include "Board.h"
#include <stdlib.h>

// Returns 1 (X wins), 2 (O wins), 3 (draw), 4 (still going)
static int EvalBoard(const int b[9])
{
    static const int lines[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},            //possible winning outcomes
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}

    };

    for (int i = 0; i < 8; i++)          //Win Checker
    {
        int a = b[lines[i][0]];
        if (a != 0 && a == b[lines[i][1]] && a == b[lines[i][2]]) //if a line is full
            return a;                                             //return 1 or 2. whoever place last one the game
    }
    for (int i = 0; i < 9; i++)
        if (b[i] == 0)
        return 4;                       //game still on

    return 3;                          // draw

}

static int Blocker(const int board[9], int player)
{
    static const int lines[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };

    for (int i = 0; i < 8; i++)
    {
        int a = lines[i][0], b = lines[i][1], c = lines[i][2];
        //  a is element 0   b is element 1   c is element 2
        if (board[a] == player && board[b] == player && board[c] == 0) return c;    //block player from winning
        if (board[a] == player && board[c] == player && board[b] == 0) return b;
        if (board[b] == player && board[c] == player && board[a] == 0) return a;
    }
    return -1;
}

static int MedAI(const int board[9])
{
    int move;

    move = Blocker(board, 1);   //calls the function
    if (move != -1)
        return move;

    // if the player isnt about to win, then play a random location
    int empty[9], count = 0;
    for (int i = 0; i < 9; i++)
        if (board[i] == 0) empty[count++] = i;

    return count ? empty[rand() % count] : -1;
}



void MedAI3(BoardSquares Buttons[], int n, int *turn)
{
    if (n != 3 || *turn != 2) return;   // only works on 3x3 and if it sthe computers turn

    int b[9];
    for (int i = 0; i < 9; i++)
    b[i] = Buttons[i].state;

    if (EvalBoard(b) != 4) return;      // if game is over,stop

    int move = MedAI(b);                // move = teh functions output
    if (move != -1)                     // if teh board isnt full
    {
        Buttons[move].state = 2;        //draws a circle
        *turn = 1;                      //changes back to players turn
    }
}
