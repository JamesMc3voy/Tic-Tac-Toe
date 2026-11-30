#ifndef UI_H
#define UI_H

#include <raylib.h>
#include <stdbool.h>
#include "Buttons.h"            // BoardSquares

typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_TOURNAMENT
} GameState;

// ---- Main menu ----
GameState UpdateGraphicalMenu(void);
void DrawGraphicalMenu(void);

// ---- HUD (existing) ----
void DrawGameHUD(int roundNumber, int score1, int score2, int isTournament);
bool UpdateAndDrawMenuButton(void);

// ---- Round result ----
// Draws X/O for every square without handling clicks (used while the board is frozen)
void DrawPieces(BoardSquares Buttons[], int n);
// result: 1 = P1 won, 2 = P2/Bot won, 3 = draw. matchOver: 1 on the last round of a tournament
void DrawResultBanner(int result, int vsBot, int matchOver, int score1, int score2);

// ---- In-game buttons, styled like the menu buttons ----
void DrawBoardSizeButtonsStyled(BoardSquares sizes[], int n);
void DrawPlayerButtonsStyled(BoardSquares players[]);
void DrawDifficultyButtonsStyled(BoardSquares difficulty[]);
void DrawRoundsButtonsStyled(BoardSquares rounds[]);
void DrawResetButtonStyled(BoardSquares reset[]);

#endif
