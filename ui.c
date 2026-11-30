#include <raylib.h>
#include <stdio.h>
#include "ui.h"
#include "Board.h"              // DrawX / DrawO

static Rectangle btnPvP = { 350, 300, 300, 50 };
static Rectangle btnTournament = { 350, 370, 300, 50 };
static Rectangle btnQuit = { 350, 440, 300, 50 };

// Soft colors for cards, borders, and buttons
static const Color BG_CARD           = { 255, 255, 255, 255 };
static const Color BORDER_COLOR      = { 203, 213, 225, 255 };
static const Color TITLE_COLOR       = { 30, 41, 59, 255 };
static const Color SUBTITLE_COLOR    = { 100, 116, 139, 255 };
static const Color BTN_PRIMARY       = { 59, 130, 246, 255 };
static const Color BTN_HOVER         = { 37, 99, 235, 255 };
static const Color BTN_QUIT          = { 239, 68, 68, 255 };
static const Color BTN_QUIT_HOVER    = { 220, 38, 38, 255 };
static const Color BTN_NEUTRAL_HOVER = { 226, 232, 240, 255 };

// Draws a rounded box with a soft shadow and thin border
static void DrawRoundedBox(Rectangle rect, float roundness, Color fill, Color border) {
    DrawRectangleRounded((Rectangle){ rect.x + 2, rect.y + 3, rect.width, rect.height }, roundness, 8, Fade(BLACK, 0.08f));
    DrawRectangleRounded(rect, roundness, 8, fill);
    DrawRectangleRoundedLinesEx(rect, roundness, 8, 1.5f, border);
}

// Draws a button with hover color and centered text
static void DrawMenuButton(Rectangle rect, const char *text, Color fill, Color hoverFill, Color textColor) {
    bool hovered = CheckCollisionPointRec(GetMousePosition(), rect);
    DrawRoundedBox(rect, 0.25f, hovered ? hoverFill : fill, hovered ? hoverFill : BORDER_COLOR);

    int fontSize = 20;
    int textX = (int)(rect.x + (rect.width - MeasureText(text, fontSize)) / 2.0f);
    int textY = (int)(rect.y + (rect.height - fontSize) / 2.0f);
    DrawText(text, textX, textY, fontSize, textColor);
}

void DrawGraphicalMenu(void)
{
    // Centered the title and added a short subtitle below it
    const char *title = "TIC TAC TOE";
    DrawText(title, (1000 - MeasureText(title, 44)) / 2, 120, 44, TITLE_COLOR);

    const char *subtitle = "Choose a mode";
    DrawText(subtitle, (1000 - MeasureText(subtitle, 20)) / 2, 175, 20, SUBTITLE_COLOR);

    // Added a rounded container box behind the three menu buttons
    Rectangle panel = { 325.0f, 280.0f, 350.0f, 230.0f };
    DrawRoundedBox(panel, 0.08f, BG_CARD, BORDER_COLOR);

    DrawMenuButton(btnPvP, "Freeplay", BTN_PRIMARY, BTN_HOVER, WHITE);
    DrawMenuButton(btnTournament, "Tournament Mode", BTN_PRIMARY, BTN_HOVER, WHITE);
    DrawMenuButton(btnQuit, "Quit Game", BTN_QUIT, BTN_QUIT_HOVER, WHITE);
}

GameState UpdateGraphicalMenu(void)
{
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        Vector2 mousePos = GetMousePosition();

        if (CheckCollisionPointRec(mousePos, btnPvP)) {
            return STATE_PLAYING;
        }
        else if (CheckCollisionPointRec(mousePos, btnTournament)) {
            return STATE_TOURNAMENT;
        }
        else if (CheckCollisionPointRec(mousePos, btnQuit)) {
            CloseWindow();
        }
    }
    return STATE_MENU;
}

// Draws the round, score, and return hint in a matching rounded card
void DrawGameHUD(int roundNumber, int score1, int score2, int isTournament)
{
    Rectangle hudCard = { 16.0f, 14.0f, 310.0f, 102.0f };
    DrawRoundedBox(hudCard, 0.14f, BG_CARD, BORDER_COLOR);

    char roundText[50];
    char scoreText[50];
    sprintf(roundText, "Round: %d (%s)", roundNumber, isTournament ? "Tournament" : "Freeplay");
    sprintf(scoreText, "Score - X: %d | O: %d", score1, score2);

    DrawText(roundText, 28, 24, 18, TITLE_COLOR);
    DrawText(scoreText, 28, 50, 18, TITLE_COLOR);
    DrawText("Press ESC to return to Menu", 28, 80, 15, SUBTITLE_COLOR);
}

// Draws a clickable Menu button on the game screen and returns true when clicked
bool UpdateAndDrawMenuButton(void)
{
    Rectangle menuBtn = { 850.0f, 20.0f, 120.0f, 44.0f };
    Color hoverBg = { 226, 232, 240, 255 };
    DrawRoundedBox(menuBtn, 0.22f, CheckCollisionPointRec(GetMousePosition(), menuBtn) ? hoverBg : BG_CARD, BORDER_COLOR);

    const char *label = "Menu";
    int textX = (int)(menuBtn.x + (menuBtn.width - MeasureText(label, 20)) / 2.0f);
    int textY = (int)(menuBtn.y + (menuBtn.height - 20) / 2.0f);
    DrawText(label, textX, textY, 20, TITLE_COLOR);

    return IsMouseButtonPressed(MOUSE_LEFT_BUTTON) && CheckCollisionPointRec(GetMousePosition(), menuBtn);
}

/**********************************************************************
* Round result
**********************************************************************/

// Draws X/O for each square. Same job as the drawing half of GameSquareSelect,
// but it never reads the mouse, so the board stays frozen while the banner shows.
void DrawPieces(BoardSquares Buttons[], int n)
{
    for (int i = 0; i < n * n; i++)
    {
        int cx = (int)Buttons[i].box.x + 50;
        int cy = (int)Buttons[i].box.y + 50;

        if (Buttons[i].state == 1)      DrawX(cx, cy);
        else if (Buttons[i].state == 2) DrawO(cx, cy);
    }
}

// Card under the board announcing who won the round (and the match on the last round)
void DrawResultBanner(int result, int vsBot, int matchOver, int score1, int score2)
{
    const char *p2 = vsBot ? "Bot" : "Player 2";
    char title[64];
    char sub[64];
    Color accent;

    if (result == 1)      { snprintf(title, sizeof title, "Player 1 (X) wins the round!"); accent = RED; }
    else if (result == 2) { snprintf(title, sizeof title, "%s (O) wins the round!", p2);   accent = BLUE; }
    else                  { snprintf(title, sizeof title, "It is a draw!");                accent = GRAY; }

    if (!matchOver)               snprintf(sub, sizeof sub, "Next round starting...");
    else if (score1 > score2)     snprintf(sub, sizeof sub, "Match over: Player 1 wins %d-%d", score1, score2);
    else if (score2 > score1)     snprintf(sub, sizeof sub, "Match over: %s wins %d-%d", p2, score2, score1);
    else                          snprintf(sub, sizeof sub, "Match over: tied %d-%d", score1, score2);

    Rectangle panel = { 100.0f, 515.0f, 400.0f, 70.0f };
    DrawRoundedBox(panel, 0.2f, BG_CARD, accent);

    DrawText(title, (int)(panel.x + (panel.width - MeasureText(title, 24)) / 2.0f), (int)panel.y + 10, 24, TITLE_COLOR);
    DrawText(sub,   (int)(panel.x + (panel.width - MeasureText(sub, 16)) / 2.0f),   (int)panel.y + 42, 16, SUBTITLE_COLOR);
}

/**********************************************************************
* In-game buttons styled like the menu buttons
* (same box, shadow, hover; they only READ the arrays from Buttons.c)
**********************************************************************/

// Selected = filled blue like the menu buttons, not selected = white card
static void DrawToggleButton(Rectangle rect, const char *text, bool selected)
{
    if (selected) DrawMenuButton(rect, text, BTN_PRIMARY, BTN_HOVER, WHITE);
    else          DrawMenuButton(rect, text, BG_CARD, BTN_NEUTRAL_HOVER, TITLE_COLOR);
}

static void DrawButtonGroup(BoardSquares b[], const char *labels[], int count, int selected)
{
    for (int i = 0; i < count; i++)
        DrawToggleButton(b[i].box, labels[i], i == selected);
}

// index of the button whose state is 1, or -1
static int SelectedIndex(BoardSquares b[], int count)
{
    for (int i = 0; i < count; i++)
        if (b[i].state == 1) return i;
    return -1;
}

void DrawBoardSizeButtonsStyled(BoardSquares sizes[], int n)
{
    const char *labels[2] = { "3x3", "4x4" };
    DrawButtonGroup(sizes, labels, 2, (n == 3) ? 0 : 1);          // n is the truth, not the button state
}

void DrawPlayerButtonsStyled(BoardSquares players[])
{
    const char *labels[2] = { "Player", "Bot" };
    DrawButtonGroup(players, labels, 2, (players[1].state == 1) ? 1 : 0);   // nothing clicked yet = Player
}

void DrawDifficultyButtonsStyled(BoardSquares difficulty[])
{
    const char *labels[3] = { "Easy", "Medium", "Hard" };
    DrawButtonGroup(difficulty, labels, 3, SelectedIndex(difficulty, 3));
}

void DrawRoundsButtonsStyled(BoardSquares rounds[])
{
    const char *labels[3] = { "1", "3", "5" };
    DrawButtonGroup(rounds, labels, 3, SelectedIndex(rounds, 3));
}

void DrawResetButtonStyled(BoardSquares reset[])
{
    DrawMenuButton(reset[0].box, "Reset", BTN_QUIT, BTN_QUIT_HOVER, WHITE);
}
