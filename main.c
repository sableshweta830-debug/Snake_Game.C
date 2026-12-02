#include "game.h"
#include "graphics.h"
#include "menu.h"
#include <math.h>

static Vector2 GetVirtualMouse(Rectangle destRect)
{
    Vector2 raw = GetMousePosition();
    float vx = (raw.x - destRect.x) * (VIRTUAL_WIDTH / destRect.width);
    float vy = (raw.y - destRect.y) * (VIRTUAL_HEIGHT / destRect.height);
    return (Vector2){vx, vy};
}

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(VIRTUAL_WIDTH, VIRTUAL_HEIGHT, "Snake Evolution - Ultimate Arcade Game");
    SetWindowMinSize(800, 450);
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    InitAudioDevice();

    RenderTexture2D target = LoadRenderTexture(VIRTUAL_WIDTH, VIRTUAL_HEIGHT);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);

    GameState state;
    Game_Init(&state);

    while (!WindowShouldClose() && !state.shouldExit) {
        float dt = GetFrameTime();
        if (dt > 0.05f) dt = 0.05f;

        float winW = (float)GetScreenWidth();
        float winH = (float)GetScreenHeight();
        float scale = fminf(winW / VIRTUAL_WIDTH, winH / VIRTUAL_HEIGHT);
        if (scale <= 0.001f) scale = 0.001f;
        Rectangle destRect = {
            (winW - VIRTUAL_WIDTH * scale) * 0.5f,
            (winH - VIRTUAL_HEIGHT * scale) * 0.5f,
            VIRTUAL_WIDTH * scale,
            VIRTUAL_HEIGHT * scale
        };

        Vector2 vMouse = GetVirtualMouse(destRect);
        Game_Update(&state, dt);
        Menu_Update(&state, vMouse, dt);

        BeginTextureMode(target);
            Graphics_DrawBackground(&state);
            if (state.currentScreen == SCREEN_PLAYING || state.currentScreen == SCREEN_PAUSED) {
                Graphics_DrawGameplay(&state);
            }
            Menu_Draw(&state, vMouse);
            Graphics_DrawTransition(&state);
        EndTextureMode();

        BeginDrawing();
            ClearBackground(BLACK);
            Rectangle srcRect = { 0.0f, 0.0f, (float)target.texture.width, (float)-target.texture.height };
            DrawTexturePro(target.texture, srcRect, destRect, (Vector2){0, 0}, 0.0f, WHITE);
        EndDrawing();
    }

    Game_Shutdown(&state);
    UnloadRenderTexture(target);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
