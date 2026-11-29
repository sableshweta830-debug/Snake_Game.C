#include "graphics.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

ThemePalette Graphics_GetPalette(ThemeId theme)
{
    ThemePalette p;
    switch (theme) {
        case THEME_SYNTHWAVE:
            p.bgDark      = (Color){12, 10, 28, 255};
            p.bgGrid      = (Color){42, 24, 72, 120};
            p.panelBg     = (Color){22, 16, 48, 232};
            p.panelBorder = (Color){255, 64, 180, 255};
            p.primary     = (Color){0, 245, 212, 255};
            p.secondary   = (Color){255, 64, 180, 255};
            p.accent      = (Color){160, 100, 255, 255};
            p.foodNormal  = (Color){255, 70, 130, 255};
            p.foodBonus   = (Color){255, 215, 64, 255};
            p.obstacle    = (Color){165, 75, 255, 255};
            p.textMain    = (Color){242, 245, 255, 255};
            p.textDim     = (Color){165, 155, 200, 255};
            break;
        case THEME_TOXIC_PLASMA:
            p.bgDark      = (Color){9, 16, 14, 255};
            p.bgGrid      = (Color){22, 52, 42, 120};
            p.panelBg     = (Color){14, 26, 22, 232};
            p.panelBorder = (Color){57, 255, 20, 255};
            p.primary     = (Color){57, 255, 20, 255};
            p.secondary   = (Color){0, 210, 160, 255};
            p.accent      = (Color){210, 255, 60, 255};
            p.foodNormal  = (Color){255, 85, 85, 255};
            p.foodBonus   = (Color){255, 230, 50, 255};
            p.obstacle    = (Color){60, 180, 145, 255};
            p.textMain    = (Color){236, 255, 242, 255};
            p.textDim     = (Color){140, 185, 165, 255};
            break;
        case THEME_CYBER_NEON:
        default:
            p.bgDark      = (Color){10, 12, 24, 255};
            p.bgGrid      = (Color){32, 38, 72, 120};
            p.panelBg     = (Color){16, 20, 40, 235};
            p.panelBorder = (Color){0, 240, 255, 255};
            p.primary     = (Color){40, 255, 130, 255};
            p.secondary   = (Color){185, 75, 255, 255};
            p.accent      = (Color){0, 240, 255, 255};
            p.foodNormal  = (Color){255, 75, 120, 255};
            p.foodBonus   = (Color){255, 215, 60, 255};
            p.obstacle    = (Color){170, 75, 255, 255};
            p.textMain    = (Color){240, 248, 255, 255};
            p.textDim     = (Color){150, 165, 205, 255};
            break;
    }
    return p;
}

float Graphics_GetCellSize(void)
{
    return 28.0f;
}

Vector2 Graphics_GetBoardOrigin(void)
{
    float cell = Graphics_GetCellSize();
    float boardW = GRID_WIDTH * cell;
    return (Vector2){ (VIRTUAL_WIDTH - boardW) * 0.5f, 114.0f };
}

Vector2 Graphics_GridToScreen(int gx, int gy)
{
    Vector2 origin = Graphics_GetBoardOrigin();
    float cell = Graphics_GetCellSize();
    return (Vector2){
        origin.x + (gx + 0.5f) * cell,
        origin.y + (gy + 0.5f) * cell
    };
}

void Graphics_DrawGlowCircle(Vector2 center, float radius, Color color, float glowScale)
{
    Color c1 = color; c1.a = 30;
    Color c2 = color; c2.a = 72;
    DrawCircleV(center, radius * glowScale * 1.4f, c1);
    DrawCircleV(center, radius * glowScale, c2);
    DrawCircleV(center, radius, color);
}

void Graphics_DrawNeonPanel(Rectangle rect, Color bg, Color border, float roundness)
{
    Color glow = border;
    glow.a = 40;
    Rectangle outer = { rect.x - 3, rect.y - 3, rect.width + 6, rect.height + 6 };
    DrawRectangleRounded(outer, roundness, 10, glow);
    DrawRectangleRounded(rect, roundness, 10, bg);
    DrawRectangleRoundedLinesEx(rect, roundness, 10, 2.0f, border);
}

void Graphics_DrawCenteredText(const char *text, int centerX, int y, int fontSize, Color color)
{
    int w = MeasureText(text, fontSize);
    DrawText(text, centerX - w / 2, y, fontSize, color);
}

void Graphics_DrawBackground(const GameState *state)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    ClearBackground(pal.bgDark);

    float t = state->globalTime;
    Color glowA = pal.secondary; glowA.a = 24;
    Color glowB = pal.accent;    glowB.a = 22;
    DrawCircle((int)(240 + sinf(t * 0.5f) * 60), (int)(180 + cosf(t * 0.4f) * 40), 250, glowA);
    DrawCircle((int)(1040 + cosf(t * 0.45f) * 60), (int)(540 + sinf(t * 0.35f) * 40), 270, glowB);

    Color gridLine = pal.bgGrid;
    gridLine.a = 48;
    int offset = (int)(t * 16.0f) % 40;
    for (int x = -40 + offset; x < VIRTUAL_WIDTH; x += 40) {
        DrawLine(x, 0, x, VIRTUAL_HEIGHT, gridLine);
    }
    for (int y = -40 + offset; y < VIRTUAL_HEIGHT; y += 40) {
        DrawLine(0, y, VIRTUAL_WIDTH, y, gridLine);
    }
}

static Vector2 LerpGridPos(int prevGx, int prevGy, int gx, int gy, float t, Vector2 shake)
{
    if (abs(gx - prevGx) > 1 || abs(gy - prevGy) > 1) {
        Vector2 p = Graphics_GridToScreen(gx, gy);
        return (Vector2){ p.x + shake.x, p.y + shake.y };
    }
    Vector2 a = Graphics_GridToScreen(prevGx, prevGy);
    Vector2 b = Graphics_GridToScreen(gx, gy);
    return (Vector2){ a.x + (b.x - a.x) * t + shake.x, a.y + (b.y - a.y) * t + shake.y };
}

static Color GetPowerUpColor(PowerUpType type, ThemePalette pal)
{
    switch (type) {
        case POWERUP_SPEED_BOOST:   return pal.accent;
        case POWERUP_SLOW_MOTION:   return pal.secondary;
        case POWERUP_DOUBLE_SCORE:  return pal.foodBonus;
        case POWERUP_BONUS_FOOD:    return (Color){255, 110, 210, 255};
        case POWERUP_INVINCIBILITY: return WHITE;
        default:                    return pal.accent;
    }
}

static const char *GetPowerUpBadge(PowerUpType type)
{
    switch (type) {
        case POWERUP_SPEED_BOOST:   return "SPD";
        case POWERUP_SLOW_MOTION:   return "SLW";
        case POWERUP_DOUBLE_SCORE:  return "2X";
        case POWERUP_BONUS_FOOD:    return "+50";
        case POWERUP_INVINCIBILITY: return "SHD";
        default:                    return "?";
    }
}

void Graphics_DrawHUD(const GameState *state)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    Rectangle hudRect = { 80.0f, 16.0f, VIRTUAL_WIDTH - 160.0f, 82.0f };
    Graphics_DrawNeonPanel(hudRect, pal.panelBg, pal.panelBorder, 0.22f);

    DrawText("SCORE", 108, 26, 14, pal.textDim);
    DrawText(TextFormat("%d", state->score), 108, 44, 28, pal.primary);

    DrawText("HIGH SCORE", 268, 26, 14, pal.textDim);
    DrawText(TextFormat("%d", state->highScore), 268, 44, 28, pal.foodBonus);

    DrawText("LEVEL", 460, 26, 14, pal.textDim);
    DrawText(TextFormat("%d / %d", state->level, MAX_LEVEL), 460, 44, 26, pal.accent);

    int progressInLevel = state->foodsEaten % FOODS_PER_LEVEL;
    float pct = (float)progressInLevel / (float)FOODS_PER_LEVEL;
    Rectangle barBg = { 460.0f, 75.0f, 130.0f, 8.0f };
    DrawRectangleRounded(barBg, 0.5f, 4, (Color){30, 38, 68, 255});
    if (pct > 0.01f) {
        Rectangle barFill = { 460.0f, 75.0f, 130.0f * pct, 8.0f };
        DrawRectangleRounded(barFill, 0.5f, 4, pal.primary);
    }

    DrawText("MODE", 640, 26, 14, pal.textDim);
    DrawText(Game_GetModeName(state->mode), 640, 46, 20, pal.secondary);

    if (state->mode == MODE_TIME_CHALLENGE) {
        Color tCol = (state->timeRemaining <= 15.0f) ? pal.foodNormal : pal.accent;
        DrawText("TIME", 870, 26, 14, pal.textDim);
        DrawText(TextFormat("%.1fs", state->timeRemaining), 870, 44, 28, tCol);
    } else {
        DrawText("DIFFICULTY", 870, 26, 14, pal.textDim);
        DrawText(Game_GetDifficultyName(state->settings.difficulty), 870, 46, 22, pal.textMain);
    }

    if (state->activeBuff != POWERUP_NONE && state->activeBuffTimer > 0.0f) {
        Color bCol = GetPowerUpColor(state->activeBuff, pal);
        Rectangle buffRect = { 1035.0f, 28.0f, 145.0f, 54.0f };
        Graphics_DrawNeonPanel(buffRect, (Color){24, 30, 56, 230}, bCol, 0.3f);
        DrawText(Game_GetPowerUpName(state->activeBuff), 1046, 36, 14, bCol);
        DrawText(TextFormat("%.1fs", state->activeBuffTimer), 1046, 56, 18, WHITE);
    } else {
        DrawText("P / ESC: PAUSE", 1042, 48, 16, pal.textDim);
    }
}

static void DrawParticlesAndPopups(const GameState *state)
{
    for (int i = 0; i < MAX_PARTICLES; i++) {
        const Particle *p = &state->particles[i];
        if (!p->active) continue;
        float alpha = p->life / p->maxLife;
        Color c = ColorAlpha(p->color, alpha);
        Graphics_DrawGlowCircle(p->pos, p->radius * alpha, c, 1.3f);
    }

    for (int i = 0; i < MAX_POPUPS; i++) {
        const ScorePopup *sp = &state->popups[i];
        if (!sp->active) continue;
        float alpha = sp->life / sp->maxLife;
        int tw = MeasureText(sp->text, 20);
        DrawText(sp->text, (int)sp->pos.x - tw / 2, (int)sp->pos.y, 20, ColorAlpha(sp->color, alpha));
    }
}

void Graphics_DrawGameplay(const GameState *state)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    Vector2 origin = Graphics_GetBoardOrigin();
    float cell = Graphics_GetCellSize();

    Vector2 shake = {0, 0};
    if (state->shakeTimer > 0.0f) {
        float mag = state->shakeTimer * 18.0f;
        shake.x = sinf(state->globalTime * 75.0f) * mag;
        shake.y = cosf(state->globalTime * 68.0f) * mag;
    }

    Rectangle boardRect = { origin.x + shake.x, origin.y + shake.y, GRID_WIDTH * cell, GRID_HEIGHT * cell };
    Color borderCol = state->invincibleActive ? WHITE : pal.accent;
    Graphics_DrawNeonPanel(boardRect, (Color){12, 16, 30, 235}, borderCol, 0.03f);

    Color cellLine = pal.bgGrid;
    cellLine.a = 60;
    for (int x = 1; x < GRID_WIDTH; x++) {
        float px = boardRect.x + x * cell;
        DrawLineV((Vector2){px, boardRect.y}, (Vector2){px, boardRect.y + boardRect.height}, cellLine);
    }
    for (int y = 1; y < GRID_HEIGHT; y++) {
        float py = boardRect.y + y * cell;
        DrawLineV((Vector2){boardRect.x, py}, (Vector2){boardRect.x + boardRect.width, py}, cellLine);
    }

    /* Obstacles */
    for (int r = 0; r < GRID_HEIGHT; r++) {
        for (int c = 0; c < GRID_WIDTH; c++) {
            if (!state->obstacles[r][c]) continue;
            Rectangle obs = { boardRect.x + c * cell + 2.0f, boardRect.y + r * cell + 2.0f, cell - 4.0f, cell - 4.0f };
            Color obsGlow = pal.obstacle; obsGlow.a = 45;
            DrawRectangleRounded((Rectangle){obs.x - 2, obs.y - 2, obs.width + 4, obs.height + 4}, 0.25f, 4, obsGlow);
            DrawRectangleRounded(obs, 0.25f, 4, (Color){36, 22, 64, 240});
            DrawRectangleRoundedLinesEx(obs, 0.25f, 4, 2.0f, pal.obstacle);
            DrawLineEx((Vector2){obs.x + 5, obs.y + 5}, (Vector2){obs.x + obs.width - 5, obs.y + obs.height - 5}, 1.5f, pal.obstacle);
            DrawLineEx((Vector2){obs.x + obs.width - 5, obs.y + 5}, (Vector2){obs.x + 5, obs.y + obs.height - 5}, 1.5f, pal.obstacle);
        }
    }

    /* Food */
    Vector2 fPos = Graphics_GridToScreen(state->foodX, state->foodY);
    fPos.x += shake.x; fPos.y += shake.y;
    float pulse = 1.0f + 0.16f * sinf(state->foodPulse);
    Color fCol = (state->foodType == FOOD_BONUS) ? pal.foodBonus : pal.foodNormal;
    float fRad = (state->foodType == FOOD_BONUS) ? cell * 0.43f : cell * 0.34f;
    Graphics_DrawGlowCircle(fPos, fRad * pulse, fCol, 1.55f);
    DrawCircleV((Vector2){fPos.x - fRad * 0.26f, fPos.y - fRad * 0.26f}, fRad * 0.22f, WHITE);

    /* Eat expansion ring */
    if (state->eatAnimTimer > 0.0f) {
        float ringProgress = 1.0f - (state->eatAnimTimer / 0.25f);
        Vector2 hPos = Graphics_GridToScreen(state->x, state->y);
        DrawCircleLines((int)hPos.x, (int)hPos.y, cell * (0.5f + ringProgress * 0.9f),
                        ColorAlpha(pal.primary, 1.0f - ringProgress));
    }

    /* Power-up orb */
    if (state->mapPowerUp != POWERUP_NONE) {
        Vector2 pPos = Graphics_GridToScreen(state->powerUpX, state->powerUpY);
        pPos.x += shake.x; pPos.y += shake.y;
        Color pCol = GetPowerUpColor(state->mapPowerUp, pal);
        float pPulse = 1.0f + 0.14f * sinf(state->globalTime * 6.0f);
        Graphics_DrawGlowCircle(pPos, cell * 0.42f * pPulse, pCol, 1.5f);
        DrawCircleLines((int)pPos.x, (int)pPos.y, cell * 0.52f, WHITE);
        const char *badge = GetPowerUpBadge(state->mapPowerUp);
        int bw = MeasureText(badge, 10);
        DrawText(badge, (int)pPos.x - bw / 2, (int)pPos.y - 5, 10, BLACK);
    }

    /* Snake tail */
    float prog = state->moveProgress;
    for (int i = state->tailLength - 1; i >= 0; i--) {
        if (state->tailX[i] < 0) continue;
        Vector2 segPos = LerpGridPos(state->prevTailX[i], state->prevTailY[i], state->tailX[i], state->tailY[i], prog, shake);
        float ratio = 1.0f - (float)i / (float)(state->tailLength + 2);
        float rad = cell * (0.30f + 0.14f * ratio);
        Color segCol = state->invincibleActive
            ? ColorAlpha(WHITE, 0.85f)
            : ((i % 2 == 0) ? pal.primary : ColorAlpha(pal.accent, 0.92f));
        Graphics_DrawGlowCircle(segPos, rad, segCol, 1.25f);
    }

    /* Snake head */
    Vector2 headPos = LerpGridPos(state->prevX, state->prevY, state->x, state->y, prog, shake);
    float headScale = 1.0f + (state->eatAnimTimer > 0.0f ? 0.22f * (state->eatAnimTimer / 0.25f) : 0.0f);
    Color headCol = state->invincibleActive ? WHITE : pal.primary;
    Graphics_DrawGlowCircle(headPos, cell * 0.48f * headScale, headCol, 1.5f);

    Vector2 dirVec = {1, 0};
    switch (state->direction) {
        case DIR_UP:    dirVec = (Vector2){0, -1}; break;
        case DIR_DOWN:  dirVec = (Vector2){0, 1};  break;
        case DIR_LEFT:  dirVec = (Vector2){-1, 0}; break;
        case DIR_RIGHT: dirVec = (Vector2){1, 0};  break;
        default: break;
    }
    if (sinf(state->globalTime * 10.0f) > 0.2f) {
        Vector2 tStart = { headPos.x + dirVec.x * cell * 0.42f, headPos.y + dirVec.y * cell * 0.42f };
        Vector2 tEnd   = { headPos.x + dirVec.x * cell * 0.68f, headPos.y + dirVec.y * cell * 0.68f };
        DrawLineEx(tStart, tEnd, 2.0f, pal.foodNormal);
    }
    Vector2 perp = { -dirVec.y, dirVec.x };
    Vector2 eye1 = { headPos.x + dirVec.x * 5.0f + perp.x * 5.5f, headPos.y + dirVec.y * 5.0f + perp.y * 5.5f };
    Vector2 eye2 = { headPos.x + dirVec.x * 5.0f - perp.x * 5.5f, headPos.y + dirVec.y * 5.0f - perp.y * 5.5f };
    DrawCircleV(eye1, 4.0f, WHITE);
    DrawCircleV(eye2, 4.0f, WHITE);
    DrawCircleV((Vector2){eye1.x + dirVec.x * 1.2f, eye1.y + dirVec.y * 1.2f}, 2.0f, BLACK);
    DrawCircleV((Vector2){eye2.x + dirVec.x * 1.2f, eye2.y + dirVec.y * 1.2f}, 2.0f, BLACK);

    DrawParticlesAndPopups(state);
    Graphics_DrawHUD(state);

    if (state->levelBannerTimer > 0.0f) {
        float alpha = (state->levelBannerTimer < 0.5f) ? (state->levelBannerTimer / 0.5f) : 1.0f;
        Rectangle banner = { VIRTUAL_WIDTH * 0.5f - 210.0f, 130.0f, 420.0f, 54.0f };
        Graphics_DrawNeonPanel(banner, ColorAlpha(pal.panelBg, 0.9f * alpha), ColorAlpha(pal.primary, alpha), 0.35f);
        Graphics_DrawCenteredText(TextFormat("LEVEL %d UNLOCKED!", state->level),
                                  VIRTUAL_WIDTH / 2, 144, 26, ColorAlpha(pal.primary, alpha));
    }
}

void Graphics_DrawTransition(const GameState *state)
{
    DrawParticlesAndPopups(state);
    if (state->transitionAlpha > 0.01f) {
        DrawRectangle(0, 0, VIRTUAL_WIDTH, VIRTUAL_HEIGHT, ColorAlpha(BLACK, state->transitionAlpha));
    }
}
