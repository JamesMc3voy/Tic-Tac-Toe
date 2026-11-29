/**********************************************************************
*Title              :   Tic Tac Toe Project
*FileName           :   Board.h
*Authors            :   James
*Origin Date        :   9/Nov/2026
************************************************************************/
/**********************************************************
*Includes
**********************************************************/
#ifndef BOARD_H // prevents the header files from being inlcuded more than once
#define BOARD_H
#ifndef UI_H
#define UI_H
#include <raylib.h>

/************ History Of Changes *************************************
Date        Initials        Description
10/11/26    JM              DrawBoard
10/11/26    JM              DrawX
10/11/26    JM              DrawO
*********************************************************************/
typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_TOURNAMENT
} GameState;

void DrawGraphicalMenu(void);
GameState UpdateGraphicalMenu(void);

void DrawBoard(int start_x_vert, int start_y_vert, int start_x_horiz, int start_y_horiz, int n);

void DrawX(int x, int y);
void DrawO(int x, int y);

#endif
#endif
