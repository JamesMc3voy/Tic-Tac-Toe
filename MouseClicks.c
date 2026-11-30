/**********************************************************************
*Title              :   Tic Tac Toe Project
*FileName           :   MouseClicks.c
*Authors            :   James
*Origin Date        :   14/Nov/2026
************************************************************************/
/**********************************************************
*Includes
**********************************************************/
#include "Buttons.h"
#include"Board.h"

/************ History Of Changes *************************************
Date        Initials        Description
14/11/26    JM              Created BoardSize select
14/11/26    JM              GameSquareSelect
16/11/26    JM              Playerselect
23/11/26    JM              Select Difficulty
23/11/26    JM              SelectRoundsMouseClick
25/11/26    JM              ResetBtnClicked
*********************************************************************/

///checks whether the user wants a 3x3 or a 4x4 board
void BoardSizeSelect(BoardSquares BoardSize[], BoardSquares Buttons[], int *n)
{
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 Cursor = GetMousePosition();
            if (CheckCollisionPointRec(Cursor, BoardSize[0].box)) // if the cursor was pressed within the box
            {
                *n = 3;
                BoardButtons(Buttons, *n);
                BoardSize[0].state = 1;//update which box was chosen by state
                BoardSize[1].state = 0;//update the other box state
            }
            //check both boxes, and assign the appropriate value to n and give n to the other funtions that are needed
            if (CheckCollisionPointRec(Cursor, BoardSize[1].box))
            {
                *n = 4;
                BoardButtons(Buttons, *n);
                BoardSize[0].state = 0;
                BoardSize[1].state = 1;
            }
        }
}

///detects what box the user chose for the game
void GameSquareSelect(BoardSquares Buttons[],int n,int *turn)//check eack box on the board whetehr its free and if the user clicks it
{
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))//is cursor clicked
        {
            Vector2 Cursor = GetMousePosition();//find the cursor
            for(int k=0;k<n*n;k++)
            {
                if (CheckCollisionPointRec(Cursor, Buttons[k].box))//check if cursor was in the box when clicked
                {
                    if(Buttons[k].state ==0)//if the box is free
                    {
                        Buttons[k].state = *turn;//update the stae for whoever turn it was
                        *turn = 3 - *turn;//update the turn
                    }
                }
            }
        }
    for (int i =0;i<n*n;i++)
    {
        int Centre_x = Buttons[i].box.x +50;//Determine the centre of the boxes
        int Centre_y = Buttons[i].box.y +50;
        switch(Buttons[i].state){//using the for loop above, check the state of eack box, and draw the apprporiate move
        case 1:
            DrawX(Centre_x,Centre_y);//call the draw x func6tion
            break;
        case 2:
            DrawO(Centre_x,Centre_y);//call the draw O function
            break;
        case 0://do nothing
            default:
        }
    }
}

///checks what player mode the user chose
void PlayerSelect(BoardSquares players[])
{
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 Cursor = GetMousePosition();
            if (CheckCollisionPointRec(Cursor, players[0].box))
            {
                players[0].state = 1;//update which box was chosen by state
                players[1].state = 0;//update any box that was already selected
            }
            if (CheckCollisionPointRec(Cursor, players[1].box))
            {
                players[1].state = 1;
                players[0].state = 0;
            }
        }
}

///checks what difficulty is chosen
void SelectDifficulty(BoardSquares Difficulty[])
{
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 Cursor = GetMousePosition();
            if (CheckCollisionPointRec(Cursor, Difficulty[0].box))
            {
                Difficulty[0].state = 1;//update which box was chosen by state
                Difficulty[1].state = 0;//update any box that was already selected
                Difficulty[2].state = 0;
            }
            if (CheckCollisionPointRec(Cursor, Difficulty[1].box))
            {
                Difficulty[0].state = 0;
                Difficulty[1].state = 1;
                Difficulty[2].state = 0;
            }
            if (CheckCollisionPointRec(Cursor, Difficulty[2].box))
            {
                Difficulty[0].state = 0;
                Difficulty[1].state = 0;
                Difficulty[2].state = 1;

            }
        }
}

/// checks what number of rounds were chosen
void SelectRoundsMouseClick(BoardSquares SelectRounds[])
{
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 Cursor = GetMousePosition();
            if (CheckCollisionPointRec(Cursor, SelectRounds[0].box))
            {
                SelectRounds[0].state = 1;//update which box was chosen by state
                SelectRounds[1].state = 0;//update any box that was already selected
                SelectRounds[2].state = 0;
            }
            if (CheckCollisionPointRec(Cursor, SelectRounds[1].box))
            {
                SelectRounds[0].state = 0;
                SelectRounds[1].state = 1;
                SelectRounds[2].state = 0;
            }
            if (CheckCollisionPointRec(Cursor, SelectRounds[2].box))
            {
                SelectRounds[0].state = 0;
                SelectRounds[1].state = 0;
                SelectRounds[2].state = 1;
            }
        }
}
/// check if the reset btn was pressed
void ResetBtnClicked(BoardSquares ResetBtn[])
{
    if(IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            Vector2 Cursor = GetMousePosition();
            if (CheckCollisionPointRec(Cursor, ResetBtn[0].box))
            {
                ResetBtn[0].state = 1;//if so set the state to 1
            }
        }
}
