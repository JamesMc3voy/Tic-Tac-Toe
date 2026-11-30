//3X3 Hard Mode
#include <stdio.h>
#include "HardAI3.h"
#include "Board.h"


// Returns 1 (X wins), 2 (O wins), 3 (draw), 4 (still going)
static int EvalBoard(const int b[9])
{
    static const int lines[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };

    for (int i = 0; i < 8; i++)          //Win Checker
    {
        int a = b[lines[i][0]];
        if (a != 0 && a == b[lines[i][1]] && a == b[lines[i][2]])       // if the line is full
            return a;                                                 //return 1 or 2. whoever place last won the game
    }
    for (int i = 0; i < 9; i++)
        if (b[i] == 0)
        return 4;                                            // game is still on

    return 3;                                               // draw
}

// Runs on a practice board
static int Minimax(int b[9], int numMaximizing, int depth)
{
    int result = EvalBoard(b);

    if (result == 1) return depth - 10;   // X wins
    if (result == 2) return 10 - depth;   // O wins
    if (result == 3) return 0;            // draw

    int best = numMaximizing ? -1000 : 1000;     // O starts low // X starts high
    // reading forward
    for (int i = 0; i < 9; i++)
    {
        if (b[i] == 0)
        {
            b[i] = numMaximizing ? 2 : 1;
            int score = Minimax(b, !numMaximizing, depth + 1);  //checks ahead
            b[i] = 0;                                           // clears board

            if (numMaximizing  && score > best) best = score;           // O for maximun score
            if (!numMaximizing && score < best) best = score;           // X for minimum score
        }
    }
    return best;                //has read possible outcomes and returns the best
}


static int BestMove(const int board[9])
{
    int b[9];
    for (int i = 0; i < 9; i++)
        b[i] = board[i];            //coppies board

    int bestScore = -1000;
    int move = -1;

    for (int i = 0; i < 9; i++)
    {
        if (b[i] == 0)                          //if square is empty
        {
            b[i] = 2;                           // place an O
            int score = Minimax(b, 0, 1);       // play through the game on the fake board
            b[i] = 0;                           //erases all the data

            if (score > bestScore)              // finds the best possible outcome
            {
                bestScore = score;
                move = i;
            }
        }
    }
    return move;
}

void HardAI3(BoardSquares Buttons[], int n, int *turn)
{
    if (n != 3 || *turn != 2) return;   // only works on 3x3 and if its teh computers turn
    int b[9];
    for (int i = 0; i < 9; i++) b[i] = Buttons[i].state;

    if (EvalBoard(b) != 4) return;      // if game is over,stop
    int move = BestMove(b);             //move = the functions output
    if (move != -1)                     // if teh board isnt full
    {
        Buttons[move].state = 2;        //draws a circle
        *turn = 1;                      //changes back to players turn
    }
}
