/**********************************************************************
*Title              :   Tic Tac Toe Project
*FileName           :   Winner.h
*Authors            :   James
*Origin Date        :   14/Nov/2026
************************************************************************/
/**********************************************************
*Includes
**********************************************************/
//ifndef WINNER_H
#define WINNER_H
#include"Buttons.h"

/************ History Of Changes *************************************
Date        Initials        Description
14/11/26    JM               created Check winner 3x3
17/11/26    JM               Created Check winner 4x4
*********************************************************************/

void CheckWinner3x3(BoardSquares Buttons[], int n, int *winner);//checks for a winner in a 3x3 board

void CheckWinner4x4(BoardSquares Buttons[], int n, int *winner);//checks for a winner in a 4x4 board

//#endif
