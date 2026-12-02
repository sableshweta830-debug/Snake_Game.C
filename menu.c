#include "menu.h"
#include "graphics.h"
#include <math.h>
#include <stdio.h>

static bool DrawNeonButton(const GameState *state, Rectangle rect, const char *label, Vector2 mousePos,
                           Color accent, Color bg, Color textCol, int fontSize)
{
    bool hovered = !state->transitioning && CheckCollisionPointRec(mousePos, rect);
    Rectangle drawRect = rect;
    if (hovered) {
        drawRect.x -= 4.0f;
        drawRect.y -= 2.0f;
        drawRect.width += 8.0f;
        drawRect.height += 4.0f;
    }

    Color fill = hovered ? ColorAlpha(accent, 0.24f) : bg;
    Color border = hovered ? WHITE : accent;
    Graphics_DrawNeonPanel(drawRect, fill, border, 0.28f);

    if (label && label[0] != '\0') {
        int tw = MeasureText(label, fontSize);
        int tx = (int)(drawRect.x + (drawRect.width - tw) * 0.5f);
        int ty = (int)(drawRect.y + (drawRect.height - fontSize) * 0.5f);
        DrawText(label, tx, ty, fontSize, hovered ? WHITE : textCol);
    }

    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

static void DrawLogoHeader(const GameState *state, int yPos)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    float bob = sinf(state->globalTime * 2.4f) * 4.0f;
    Graphics_DrawCenteredText("SNAKE EVOLUTION", VIRTUAL_WIDTH / 2 + 3, yPos + 3 + (int)bob, 60, ColorAlpha(pal.secondary, 0.55f));
    Graphics_DrawCenteredText("SNAKE EVOLUTION", VIRTUAL_WIDTH / 2, yPos + (int)bob, 60, pal.primary);
    Graphics_DrawCenteredText("ULTIMATE ARCADE EDITION", VIRTUAL_WIDTH / 2, yPos + 68, 22, pal.accent);
}

void Menu_Update(GameState *state, Vector2 mousePos, float dt)
{
    (void)mousePos;
    (void)dt;
    if (state->transitioning) return;

    switch (state->currentScreen) {
        case SCREEN_WELCOME:
            if (GetKeyPressed() != 0 || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                Game_PlayClick(state);
                Game_RequestScreen(state, SCREEN_MENU);
            }
            break;
        case SCREEN_MODE_SELECT:
        case SCREEN_DIFFICULTY:
        case SCREEN_INSTRUCTIONS:
        case SCREEN_SETTINGS:
        case SCREEN_HIGH_SCORES:
            if (IsKeyPressed(KEY_ESCAPE)) {
                Game_PlayClick(state);
                Game_RequestScreen(state, SCREEN_MENU);
            }
            break;
        case SCREEN_PAUSED:
            if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
                Game_TogglePause(state);
            }
            break;
        default:
            break;
    }
}

static void DrawWelcomeScreen(const GameState *state)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    DrawLogoHeader(state, 150);

    float t = state->globalTime;
    for (int i = 16; i >= 0; i--) {
        float px = VIRTUAL_WIDTH * 0.5f - i * 24.0f + 180.0f;
        float py = 365.0f + sinf(t * 4.0f - i * 0.45f) * 28.0f;
        float rad = (i == 0) ? 18.0f : (14.0f - i * 0.35f);
        Color col = (i == 0) ? pal.primary : ((i % 2 == 0) ? pal.accent : pal.secondary);
        Graphics_DrawGlowCircle((Vector2){px, py}, rad, col, 1.4f);
    }

    Rectangle promptBox = { VIRTUAL_WIDTH * 0.5f - 260.0f, 480.0f, 520.0f, 68.0f };
    float pulse = 0.55f + 0.45f * sinf(t * 4.0f);
    Graphics_DrawNeonPanel(promptBox, pal.panelBg, ColorAlpha(pal.accent, pulse), 0.35f);
    Graphics_DrawCenteredText("PRESS ANY KEY OR CLICK TO CONTINUE", VIRTUAL_WIDTH / 2, 503, 22, ColorAlpha(pal.textMain, pulse));
    Graphics_DrawCenteredText("Developed in C & Raylib", VIRTUAL_WIDTH / 2, 620, 18, pal.textDim);
}

static void DrawMainMenuScreen(GameState *state, Vector2 mousePos)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    DrawLogoHeader(state, 55);

    const char *labels[6] = {
        "START GAME",
        "SELECT DIFFICULTY",
        "INSTRUCTIONS",
        "SETTINGS",
        "HIGH SCORES",
        "EXIT"
    };
    float btnW = 360.0f;
    float btnH = 58.0f;
    float startY = 190.0f;
    float gap = 16.0f;

    for (int i = 0; i < 6; i++) {
        Rectangle r = { VIRTUAL_WIDTH * 0.5f - btnW * 0.5f, startY + i * (btnH + gap), btnW, btnH };
        Color accent = (i == 0) ? pal.primary : ((i == 5) ? pal.foodNormal : pal.accent);
        if (DrawNeonButton(state, r, labels[i], mousePos, accent, pal.panelBg, pal.textMain, 22)) {
            Game_PlayClick(state);
            switch (i) {
                case 0: Game_RequestScreen(state, SCREEN_MODE_SELECT); break;
                case 1: Game_RequestScreen(state, SCREEN_DIFFICULTY);  break;
                case 2: Game_RequestScreen(state, SCREEN_INSTRUCTIONS); break;
                case 3: Game_RequestScreen(state, SCREEN_SETTINGS);    break;
                case 4: Game_RequestScreen(state, SCREEN_HIGH_SCORES); break;
                case 5: state->shouldExit = true; break;
            }
        }
    }

    Graphics_DrawCenteredText(
        TextFormat("Difficulty: %s   |   Theme: %s   |   Best Score: %d",
                   Game_GetDifficultyName(state->settings.difficulty),
                   Game_GetThemeName(state->settings.theme),
                   state->highScore),
        VIRTUAL_WIDTH / 2, 665, 18, pal.textDim);
}

static void DrawModeSelectScreen(GameState *state, Vector2 mousePos)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    Graphics_DrawCenteredText("SELECT GAME MODE", VIRTUAL_WIDTH / 2, 60, 44, pal.primary);

    const char *names[4] = { "CLASSIC MODE", "TIME CHALLENGE", "OBSTACLE MODE", "SURVIVAL MODE" };
    const char *descs[4] = {
        "10 progressive levels, classic growth & obstacles.",
        "90s countdown! Eat food to earn bonus seconds.",
        "Dense neon barrier mazes from Level 1 to 10.",
        "Endless escalation with rising speed & hazards."
    };
    Color cols[4] = { pal.primary, pal.accent, pal.secondary, pal.foodBonus };

    for (int i = 0; i < 4; i++) {
        int col = i % 2;
        int row = i / 2;
        Rectangle card = { 210.0f + col * 450.0f, 160.0f + row * 195.0f, 410.0f, 165.0f };
        if (DrawNeonButton(state, card, "", mousePos, cols[i], pal.panelBg, pal.textMain, 20)) {
            Game_PlayClick(state);
            Game_StartNewRun(state, (GameMode)i);
            Game_RequestScreen(state, SCREEN_PLAYING);
        }
        Graphics_DrawCenteredText(names[i], (int)(card.x + card.width * 0.5f), (int)card.y + 38, 26, cols[i]);
        Graphics_DrawCenteredText(descs[i], (int)(card.x + card.width * 0.5f), (int)card.y + 92, 16, pal.textDim);
    }

    Rectangle backBtn = { VIRTUAL_WIDTH * 0.5f - 140.0f, 590.0f, 280.0f, 54.0f };
    if (DrawNeonButton(state, backBtn, "BACK TO MENU", mousePos, pal.accent, pal.panelBg, pal.textMain, 20)) {
        Game_PlayClick(state);
        Game_RequestScreen(state, SCREEN_MENU);
    }
}

static void DrawDifficultyScreen(GameState *state, Vector2 mousePos)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    Graphics_DrawCenteredText("SELECT DIFFICULTY", VIRTUAL_WIDTH / 2, 70, 44, pal.accent);

    const char *titles[3] = { "EASY", "MEDIUM", "HARD" };
    const char *info[3]   = { "150ms Tick  |  Relaxed Pace", "100ms Tick  |  Arcade Balance", "65ms Tick  |  Pro Reflexes" };
    Color cols[3]         = { pal.primary, pal.foodBonus, pal.foodNormal };

    for (int i = 0; i < 3; i++) {
        Difficulty d = (Difficulty)(i + 1);
        bool selected = (state->settings.difficulty == d);
        Rectangle r = { VIRTUAL_WIDTH * 0.5f - 230.0f, 175.0f + i * 118.0f, 460.0f, 94.0f };
        if (DrawNeonButton(state, r, "", mousePos, cols[i], pal.panelBg, pal.textMain, 20)) {
            Game_PlayClick(state);
            Game_SetDifficulty(state, d);
            Game_SaveData(state);
        }
        Graphics_DrawCenteredText(selected ? TextFormat("> %s (SELECTED) <", titles[i]) : titles[i],
                                  VIRTUAL_WIDTH / 2, (int)r.y + 18, 26, cols[i]);
        Graphics_DrawCenteredText(info[i], VIRTUAL_WIDTH / 2, (int)r.y + 54, 17, pal.textDim);
    }

    Rectangle backBtn = { VIRTUAL_WIDTH * 0.5f - 140.0f, 575.0f, 280.0f, 54.0f };
    if (DrawNeonButton(state, backBtn, "BACK TO MENU", mousePos, pal.accent, pal.panelBg, pal.textMain, 20)) {
        Game_PlayClick(state);
        Game_RequestScreen(state, SCREEN_MENU);
    }
}

static void DrawInstructionsScreen(GameState *state, Vector2 mousePos)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    Graphics_DrawCenteredText("HOW TO PLAY", VIRTUAL_WIDTH / 2, 48, 42, pal.primary);

    Rectangle left = { 110.0f, 120.0f, 500.0f, 440.0f };
    Rectangle right = { 670.0f, 120.0f, 500.0f, 440.0f };
    Graphics_DrawNeonPanel(left, pal.panelBg, pal.accent, 0.1f);
    Graphics_DrawNeonPanel(right, pal.panelBg, pal.secondary, 0.1f);

    DrawText("CONTROLS & RULES", 145, 145, 24, pal.accent);
    DrawText("W / UP Arrow     : Move Up", 145, 195, 20, pal.textMain);
    DrawText("S / DOWN Arrow   : Move Down", 145, 230, 20, pal.textMain);
    DrawText("A / LEFT Arrow   : Move Left", 145, 265, 20, pal.textMain);
    DrawText("D / RIGHT Arrow  : Move Right", 145, 300, 20, pal.textMain);
    DrawText("P / SPACE / ESC  : Pause / Resume", 145, 335, 20, pal.textMain);
    DrawText("- Normal Food = +10 pts | Bonus = +30 pts", 145, 395, 18, pal.textDim);
    DrawText("- Eat 5 foods to unlock the next level (1-10)", 145, 430, 18, pal.textDim);
    DrawText("- Avoid arena walls, obstacles, and your tail", 145, 465, 18, pal.textDim);

    DrawText("POWER-UPS", 705, 145, 24, pal.secondary);
    DrawText("SPD  - Speed Boost (Faster + 15 pts)", 705, 195, 20, pal.accent);
    DrawText("SLW  - Slow Motion (Precision control)", 705, 240, 20, pal.secondary);
    DrawText("2X   - Double Score (2x points for 10s)", 705, 285, 20, pal.foodBonus);
    DrawText("+50  - Mega Feast (+50 pts + Bonus food)", 705, 330, 20, (Color){255, 110, 210, 255});
    DrawText("SHD  - Invincibility Shield (7s phase)", 705, 375, 20, WHITE);
    DrawText("Shield lets you pass obstacles & wrap walls!", 705, 435, 18, pal.textDim);

    Rectangle backBtn = { VIRTUAL_WIDTH * 0.5f - 140.0f, 595.0f, 280.0f, 54.0f };
    if (DrawNeonButton(state, backBtn, "BACK TO MENU", mousePos, pal.accent, pal.panelBg, pal.textMain, 20)) {
        Game_PlayClick(state);
        Game_RequestScreen(state, SCREEN_MENU);
    }
}

static void DrawSettingsScreen(GameState *state, Vector2 mousePos)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    Graphics_DrawCenteredText("SETTINGS", VIRTUAL_WIDTH / 2, 60, 44, pal.accent);

    Rectangle r1 = { VIRTUAL_WIDTH * 0.5f - 230.0f, 165.0f, 460.0f, 68.0f };
    Rectangle r2 = { VIRTUAL_WIDTH * 0.5f - 230.0f, 252.0f, 460.0f, 68.0f };
    Rectangle r3 = { VIRTUAL_WIDTH * 0.5f - 230.0f, 339.0f, 460.0f, 68.0f };
    Rectangle r4 = { VIRTUAL_WIDTH * 0.5f - 230.0f, 426.0f, 460.0f, 68.0f };

    if (DrawNeonButton(state, r1, TextFormat("MUSIC: %s", state->settings.musicEnabled ? "ON" : "OFF"),
                       mousePos, pal.primary, pal.panelBg, pal.textMain, 22)) {
        state->settings.musicEnabled = !state->settings.musicEnabled;
        Game_PlayClick(state);
        Game_SaveData(state);
    }
    if (DrawNeonButton(state, r2, TextFormat("SOUND FX: %s", state->settings.soundEnabled ? "ON" : "OFF"),
                       mousePos, pal.primary, pal.panelBg, pal.textMain, 22)) {
        state->settings.soundEnabled = !state->settings.soundEnabled;
        Game_PlayClick(state);
        Game_SaveData(state);
    }
    if (DrawNeonButton(state, r3, TextFormat("DIFFICULTY: %s", Game_GetDifficultyName(state->settings.difficulty)),
                       mousePos, pal.accent, pal.panelBg, pal.textMain, 22)) {
        Game_CycleDifficulty(state);
        Game_PlayClick(state);
        Game_SaveData(state);
    }
    if (DrawNeonButton(state, r4, TextFormat("THEME: %s", Game_GetThemeName(state->settings.theme)),
                       mousePos, pal.secondary, pal.panelBg, pal.textMain, 22)) {
        Game_CycleTheme(state);
        Game_PlayClick(state);
        Game_SaveData(state);
    }

    Rectangle backBtn = { VIRTUAL_WIDTH * 0.5f - 140.0f, 555.0f, 280.0f, 54.0f };
    if (DrawNeonButton(state, backBtn, "BACK TO MENU", mousePos, pal.accent, pal.panelBg, pal.textMain, 20)) {
        Game_PlayClick(state);
        Game_RequestScreen(state, SCREEN_MENU);
    }
}

static void DrawHighScoresScreen(GameState *state, Vector2 mousePos)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    Graphics_DrawCenteredText("HIGH SCORES", VIRTUAL_WIDTH / 2, 60, 44, pal.foodBonus);

    Rectangle board = { VIRTUAL_WIDTH * 0.5f - 330.0f, 140.0f, 660.0f, 380.0f };
    Graphics_DrawNeonPanel(board, pal.panelBg, pal.foodBonus, 0.1f);

    Graphics_DrawCenteredText(TextFormat("ALL-TIME BEST: %d POINTS", state->highScore),
                              VIRTUAL_WIDTH / 2, 168, 28, pal.primary);

    for (int i = 0; i < MAX_HIGH_SCORES; i++) {
        int y = 232 + i * 50;
        HighScoreEntry e = state->leaderboard[i];
        if (e.score > 0) {
            Graphics_DrawCenteredText(
                TextFormat("#%d   %d PTS   |   LVL %d   |   %s (%s)",
                           i + 1, e.score, e.level,
                           Game_GetModeName(e.mode),
                           Game_GetDifficultyName(e.difficulty)),
                VIRTUAL_WIDTH / 2, y, 18, pal.textMain);
        } else {
            Graphics_DrawCenteredText(TextFormat("#%d   ---", i + 1), VIRTUAL_WIDTH / 2, y, 18, pal.textDim);
        }
    }

    Rectangle backBtn = { VIRTUAL_WIDTH * 0.5f - 140.0f, 565.0f, 280.0f, 54.0f };
    if (DrawNeonButton(state, backBtn, "BACK TO MENU", mousePos, pal.accent, pal.panelBg, pal.textMain, 20)) {
        Game_PlayClick(state);
        Game_RequestScreen(state, SCREEN_MENU);
    }
}

static void DrawPausedOverlay(GameState *state, Vector2 mousePos)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    DrawRectangle(0, 0, VIRTUAL_WIDTH, VIRTUAL_HEIGHT, (Color){4, 6, 14, 175});

    Rectangle box = { VIRTUAL_WIDTH * 0.5f - 230.0f, 180.0f, 460.0f, 360.0f };
    Graphics_DrawNeonPanel(box, pal.panelBg, pal.accent, 0.14f);
    Graphics_DrawCenteredText("GAME PAUSED", VIRTUAL_WIDTH / 2, 212, 38, pal.accent);

    Rectangle b1 = { VIRTUAL_WIDTH * 0.5f - 150.0f, 285.0f, 300.0f, 56.0f };
    Rectangle b2 = { VIRTUAL_WIDTH * 0.5f - 150.0f, 358.0f, 300.0f, 56.0f };
    Rectangle b3 = { VIRTUAL_WIDTH * 0.5f - 150.0f, 431.0f, 300.0f, 56.0f };

    if (DrawNeonButton(state, b1, "RESUME (P)", mousePos, pal.primary, pal.bgDark, pal.textMain, 20)) {
        Game_TogglePause(state);
    }
    if (DrawNeonButton(state, b2, "RESTART", mousePos, pal.secondary, pal.bgDark, pal.textMain, 20)) {
        Game_PlayClick(state);
        Game_StartNewRun(state, state->mode);
        Game_RequestScreen(state, SCREEN_PLAYING);
    }
    if (DrawNeonButton(state, b3, "MAIN MENU", mousePos, pal.foodNormal, pal.bgDark, pal.textMain, 20)) {
        Game_PlayClick(state);
        Game_RequestScreen(state, SCREEN_MENU);
    }
}

static void DrawEndScreen(GameState *state, Vector2 mousePos, bool isVictory)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    Color accent = isVictory ? pal.primary : pal.foodNormal;
    float pop = fminf(1.0f, state->endScreenTimer * 3.0f);

    Rectangle box = { VIRTUAL_WIDTH * 0.5f - 290.0f, 115.0f + (1.0f - pop) * 30.0f, 580.0f, 480.0f };
    Graphics_DrawNeonPanel(box, pal.panelBg, accent, 0.12f);

    Graphics_DrawCenteredText(isVictory ? "VICTORY! ALL 10 LEVELS CLEARED!" : "GAME OVER",
                              VIRTUAL_WIDTH / 2, (int)box.y + 38, isVictory ? 28 : 48, accent);

    Graphics_DrawCenteredText(TextFormat("FINAL SCORE: %d", state->score), VIRTUAL_WIDTH / 2, (int)box.y + 122, 30, pal.primary);
    Graphics_DrawCenteredText(TextFormat("HIGH SCORE: %d", state->highScore), VIRTUAL_WIDTH / 2, (int)box.y + 168, 24, pal.foodBonus);
    Graphics_DrawCenteredText(TextFormat("LEVEL REACHED: %d   |   MODE: %s", state->level, Game_GetModeName(state->mode)),
                              VIRTUAL_WIDTH / 2, (int)box.y + 212, 19, pal.textDim);

    Rectangle b1 = { VIRTUAL_WIDTH * 0.5f - 160.0f, box.y + 265.0f, 320.0f, 56.0f };
    Rectangle b2 = { VIRTUAL_WIDTH * 0.5f - 160.0f, box.y + 335.0f, 320.0f, 56.0f };
    Rectangle b3 = { VIRTUAL_WIDTH * 0.5f - 160.0f, box.y + 405.0f, 320.0f, 56.0f };

    bool allowKeys = !state->transitioning;
    if (DrawNeonButton(state, b1, "PLAY AGAIN (R)", mousePos, pal.primary, pal.bgDark, pal.textMain, 20) || (allowKeys && IsKeyPressed(KEY_R))) {
        Game_PlayClick(state);
        Game_StartNewRun(state, state->mode);
        Game_RequestScreen(state, SCREEN_PLAYING);
    }
    if (DrawNeonButton(state, b2, "MAIN MENU (M)", mousePos, pal.accent, pal.bgDark, pal.textMain, 20) || (allowKeys && IsKeyPressed(KEY_M))) {
        Game_PlayClick(state);
        Game_RequestScreen(state, SCREEN_MENU);
    }
    if (DrawNeonButton(state, b3, "EXIT GAME (X)", mousePos, pal.foodNormal, pal.bgDark, pal.textMain, 20) || (allowKeys && IsKeyPressed(KEY_X))) {
        Game_PlayClick(state);
        state->shouldExit = true;
    }
}

void Menu_Draw(GameState *state, Vector2 mousePos)
{
    switch (state->currentScreen) {
        case SCREEN_WELCOME:      DrawWelcomeScreen(state); break;
        case SCREEN_MENU:         DrawMainMenuScreen(state, mousePos); break;
        case SCREEN_MODE_SELECT:  DrawModeSelectScreen(state, mousePos); break;
        case SCREEN_DIFFICULTY:   DrawDifficultyScreen(state, mousePos); break;
        case SCREEN_INSTRUCTIONS: DrawInstructionsScreen(state, mousePos); break;
        case SCREEN_SETTINGS:     DrawSettingsScreen(state, mousePos); break;
        case SCREEN_HIGH_SCORES:  DrawHighScoresScreen(state, mousePos); break;
        case SCREEN_PAUSED:       DrawPausedOverlay(state, mousePos); break;
        case SCREEN_GAME_OVER:    DrawEndScreen(state, mousePos, false); break;
        case SCREEN_VICTORY:      DrawEndScreen(state, mousePos, true); break;
        default: break;
    }
}
