//4x4 Hard Mode
#include <stdio.h>
#include "HardAI4.h"
#include "Board.h"

// Returns 1 (X wins), 2 (O wins), 3 (draw), 4 (still going)
static int EvalBoard(const int b[16])
{
    static const int lines[16][4] = {
        {0,1,2,3},{4,5,6,7},{8,9,10,11},{12,13,14,15},
        {0,4,8,12},{1,5,9,13},{2,6,10,14},{3,7,11,15},     //possible winning outcomes
        {0,5,10,15},{3,6,9,12}
    };

    for (int i = 0; i < 10; i++)                  //win chcker                                              //Win Checker
    {
        int a = b[lines[i][0]];
        if (a != 0 && a == b[lines[i][1]] && a == b[lines[i][2]] && a == b[lines[i][3]])  // if a line is full
            return a;                                                                     //return 1 or 2. whoever placed last won
    }
    for (int i = 0; i < 16; i++)
        if (b[i] == 0)
        return 4;               //game still on

    return 3;                   //draw
}

// O (2) maximizes, X (1) minimizes
static int Minimax(int b[16], int numMaximizing, int depth)
{
    int result = EvalBoard(b);

    if (result == 1) return depth - 100;   // X wins
    if (result == 2) return 100 - depth;   // O wins
    if (result == 3) return 0;            // draw
    if (depth >= 6)                       // how far foreward it looks
        return 0;

    int best = numMaximizing ? -100 : 100;      // O starts low // X starts high
    // reading forward
    for (int i = 0; i < 16; i++)
    {
        if (b[i] == 0)
        {
            b[i] = numMaximizing ? 2 : 1;
            int score = Minimax(b, !numMaximizing, depth + 1);  //checks ahead
            b[i] = 0;                                           //clears board

            if (numMaximizing  && score > best) best = score;   //O for Maximum
            if (!numMaximizing && score < best) best = score;   // X for minimum
        }
    }
    return best;        //has read possible outcomes anf returns the best
}

static int BestMove(const int board[16])
{
    int b[16];
    for (int i = 0; i < 16; i++)
        b[i] = board[i];            //copies board

    int bestScore = -1000;
    int move = -1;

    for (int i = 0; i < 16; i++)
    {
        if (b[i] == 0)                      // if square is empty
        {
            b[i] = 2;                       //place an O
            int score = Minimax(b, 0, 1);   //play through the game on the fake board
            b[i] = 0;                       //clear board

            if (score > bestScore)          //finds the best possible outcome
            {
                bestScore = score;
                move = i;
            }
        }


    }

    return move;
}

void HardAI4(BoardSquares Buttons[], int n, int *turn)
{
    if (n != 4 || *turn != 2) return;   // only works on a 4x4 and if its the computers turn

    int b[16];
    for (int i = 0; i < 16; i++) b[i] = Buttons[i].state;

    if (EvalBoard(b) != 4) return;      // if game is over, stop

    int move = BestMove(b);             // move = the functions output
    if (move != -1)                     // if the board isnt full
    {
        Buttons[move].state = 2;        // draws a circle
        *turn = 1;                      //changes back to players turn
    }
}
