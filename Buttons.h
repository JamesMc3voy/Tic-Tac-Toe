/**********************************************************************
*Title              :   Tic Tac Toe Project
*FileName           :   Buttons.h
*Authors            :   James
*Origin Date        :   10/Nov/2026
************************************************************************/
/**********************************************************
*Includes
**********************************************************/
#ifndef BUTTONS_H
#define BUTTONS_H

#include <raylib.h>

/************ History Of Changes *************************************
Date        Initials        Description
10/11/26    JM              BoardButtons
11/11/26    JM              DrawBoard Buttons
11/11/26    JM              Structure for Boxes
14/11/26    JM              BoardSizeButtons
14/11/26    JM              DrawBoardSizeButtons
14/11/26    JM              Define Max as 4
16/11/26    JM              SelectPlayerButtons
16/11/26    JM              DrawSelectPlayerButtons
21/11/26    JM              SelectDifficultyButtons
21/11/26    JM              DrawSelectDifficultyButtons
21/11/26    JM              SelectRoundsButtons
21/11/26    JM              DrawSelectRoundsButtons
23/11/26    JM              CreateNewGameBtn
23/11/26    JM              DrawNewGameBtn
*********************************************************************/
typedef struct
{
    Rectangle box;
    int state; // 0 is empty, 1 is x, 2 is o
}BoardSquares;

void BoardButtons(BoardSquares Buttons[],int n);//create the squares

void DrawBoardButtons(BoardSquares Buttons[],int n);//draw the squares

void BoardSizeButtons(BoardSquares BoardSize[]);//create the squares to choose board size

//void DrawBoardSizeButtons(BoardSquares BoardSize[]);// draw the buttons to choose size of the board

void SelectPlayerButtons(BoardSquares players[]);//create the boxes for player mode (bot or player)

//void DrawSelectPlayerButtons(BoardSquares players[]);//draw the boxes for player mode

void SelectDifficultyButtons(BoardSquares Difficulty[]);//create the difficulty select buttons

void DrawSelectDifficultyButtons(BoardSquares Difficulty[]);//draw the difficulty select buttons

void SelectRoundsButtons(BoardSquares SelectRounds[]);//create the number of rounds select buttons

//void DrawSelectRoundsButtons(BoardSquares SelectRounds[]);//draw the number of rounds select buttons

void CreateNewGameBtn(BoardSquares NewGameBtn[]);//create the box

//void DrawNewGameBtn(BoardSquares NewGameBtn[]);//draw the box

#endif
