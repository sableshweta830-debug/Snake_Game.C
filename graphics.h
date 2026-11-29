#ifndef GRAPHICS_H
#define GRAPHICS_H

#include "game.h"

typedef struct {
    Color bgDark;
    Color bgGrid;
    Color panelBg;
    Color panelBorder;
    Color primary;     /* Neon Green / main snake */
    Color secondary;   /* Neon Purple */
    Color accent;      /* Neon Cyan */
    Color foodNormal;
    Color foodBonus;
    Color obstacle;
    Color textMain;
    Color textDim;
} ThemePalette;

ThemePalette Graphics_GetPalette(ThemeId theme);
Vector2 Graphics_GetBoardOrigin(void);
float Graphics_GetCellSize(void);
Vector2 Graphics_GridToScreen(int gx, int gy);

void Graphics_DrawBackground(const GameState *state);
void Graphics_DrawGameplay(const GameState *state);
void Graphics_DrawHUD(const GameState *state);
void Graphics_DrawTransition(const GameState *state);

void Graphics_DrawGlowCircle(Vector2 center, float radius, Color color, float glowScale);
void Graphics_DrawNeonPanel(Rectangle rect, Color bg, Color border, float roundness);
void Graphics_DrawCenteredText(const char *text, int centerX, int y, int fontSize, Color color);

#endif
