#include "game.h"
#include "graphics.h"
#include "menu.h"
#include <math.h>

#if defined(PLATFORM_WEB)
    #include <emscripten/emscripten.h>
#endif

typedef struct {
    RenderTexture2D target;
    GameState state;
} AppContext;

#if defined(PLATFORM_WEB)
static AppContext *g_webCtx = NULL;

EMSCRIPTEN_KEEPALIVE void Web_Steer(int dir)
{
    if (g_webCtx && dir >= DIR_UP && dir <= DIR_RIGHT) {
        Game_Steer(&g_webCtx->state, (Direction)dir);
    }
}

EMSCRIPTEN_KEEPALIVE void Web_TogglePause(void)
{
    if (g_webCtx) {
        Game_TogglePause(&g_webCtx->state);
    }
}
#endif

static Vector2 GetVirtualMouse(Rectangle destRect)
{
    Vector2 raw = GetMousePosition();
    float vx = (raw.x - destRect.x) * (VIRTUAL_WIDTH / destRect.width);
    float vy = (raw.y - destRect.y) * (VIRTUAL_HEIGHT / destRect.height);
    return (Vector2){vx, vy};
}

static void UpdateDrawFrame(void *arg)
{
    AppContext *ctx = (AppContext *)arg;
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
    Game_Update(&ctx->state, dt);
    Menu_Update(&ctx->state, vMouse, dt);

    BeginTextureMode(ctx->target);
        Graphics_DrawBackground(&ctx->state);
        if (ctx->state.currentScreen == SCREEN_PLAYING || ctx->state.currentScreen == SCREEN_PAUSED) {
            Graphics_DrawGameplay(&ctx->state);
        }
        Menu_Draw(&ctx->state, vMouse);
        Graphics_DrawTransition(&ctx->state);
    EndTextureMode();

    BeginDrawing();
        ClearBackground(BLACK);
        Rectangle srcRect = { 0.0f, 0.0f, (float)ctx->target.texture.width, (float)-ctx->target.texture.height };
        DrawTexturePro(ctx->target.texture, srcRect, destRect, (Vector2){0, 0}, 0.0f, WHITE);
    EndDrawing();
}

int main(void)
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(VIRTUAL_WIDTH, VIRTUAL_HEIGHT, "Snake Evolution - Ultimate Arcade Game");
    SetWindowMinSize(800, 450);
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);

    InitAudioDevice();

    AppContext ctx;
    ctx.target = LoadRenderTexture(VIRTUAL_WIDTH, VIRTUAL_HEIGHT);
    SetTextureFilter(ctx.target.texture, TEXTURE_FILTER_BILINEAR);
    Game_Init(&ctx.state);

#if defined(PLATFORM_WEB)
    g_webCtx = &ctx;
    emscripten_set_main_loop_arg(UpdateDrawFrame, &ctx, 0, 1);
#else
    while (!WindowShouldClose() && !ctx.state.shouldExit) {
        UpdateDrawFrame(&ctx);
    }
#endif

    Game_Shutdown(&ctx.state);
    UnloadRenderTexture(ctx.target);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
