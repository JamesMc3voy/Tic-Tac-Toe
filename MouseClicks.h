/**********************************************************************
*Title              :   Tic Tac Toe Project
*FileName           :   MouseClicks.h
*Authors            :   James
*Origin Date        :   14/Nov/2026
************************************************************************/
/**********************************************************
*Includes
**********************************************************/
#ifndef MOUSECLICKS_H
#define MOUSECLICKS_H

/************ History Of Changes *************************************
Date        Initials        Description
14/11/26    JM              Created BoardSize select
14/11/26    JM              GameSquareSelect
16/11/26    JM              Playerselect
23/11/26    JM              Select Difficulty
23/11/26    JM              SelectRoundsMouseClick
25/11/26    JM              ResetBtnClicked
*********************************************************************/
void BoardSizeSelect(BoardSquares BoardSize[], BoardSquares Buttons[], int *n);//initialise the board select function
// as the draw board and board buttons are affected by the selections we will use bouth structures here

void GameSquareSelect(BoardSquares Buttons[],int n,int *turn);//initailaise the selecting of squares for the game

void PlayerSelect(BoardSquares players[]);//detect clicks for player mode select boxes

void SelectDifficulty(BoardSquares Difficulty[]);// to detect whether these buttons were pressed

void SelectRoundsMouseClick(BoardSquares SelectRounds[]);// to detect whether these buttons were pressed

void ResetBtnClicked(BoardSquares ResetBtn[]);//detect if the reset btn was pressed

#endif
