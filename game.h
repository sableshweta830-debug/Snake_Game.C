#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include <stdbool.h>

#define GRID_WIDTH 40
#define GRID_HEIGHT 20
#define MAX_TAIL (GRID_WIDTH * GRID_HEIGHT)

#define VIRTUAL_WIDTH 1280
#define VIRTUAL_HEIGHT 720

#define MAX_LEVEL 10
#define FOODS_PER_LEVEL 5

#define MAX_PARTICLES 160
#define MAX_POPUPS 24
#define MAX_HIGH_SCORES 5
#define MAX_DIR_QUEUE 3

typedef enum {
    SCREEN_WELCOME = 0,
    SCREEN_MENU,
    SCREEN_MODE_SELECT,
    SCREEN_DIFFICULTY,
    SCREEN_INSTRUCTIONS,
    SCREEN_SETTINGS,
    SCREEN_HIGH_SCORES,
    SCREEN_PLAYING,
    SCREEN_PAUSED,
    SCREEN_GAME_OVER,
    SCREEN_VICTORY
} ScreenState;

typedef enum {
    MODE_CLASSIC = 0,
    MODE_TIME_CHALLENGE,
    MODE_OBSTACLE,
    MODE_SURVIVAL,
    MODE_COUNT
} GameMode;

typedef enum {
    DIFF_EASY = 1,
    DIFF_MEDIUM = 2,
    DIFF_HARD = 3
} Difficulty;

typedef enum {
    DIR_NONE = 0,
    DIR_UP,
    DIR_DOWN,
    DIR_LEFT,
    DIR_RIGHT
} Direction;

typedef enum {
    FOOD_NORMAL = 0,
    FOOD_BONUS = 1
} FoodType;

typedef enum {
    POWERUP_NONE = 0,
    POWERUP_SPEED_BOOST,
    POWERUP_SLOW_MOTION,
    POWERUP_DOUBLE_SCORE,
    POWERUP_BONUS_FOOD,
    POWERUP_INVINCIBILITY
} PowerUpType;

typedef enum {
    THEME_CYBER_NEON = 0,
    THEME_SYNTHWAVE,
    THEME_TOXIC_PLASMA,
    THEME_COUNT
} ThemeId;

typedef struct {
    bool musicEnabled;
    bool soundEnabled;
    Difficulty difficulty;
    ThemeId theme;
    GameMode lastMode;
} GameSettings;

typedef struct {
    int score;
    int level;
    GameMode mode;
    Difficulty difficulty;
} HighScoreEntry;

typedef struct {
    Vector2 pos;
    Vector2 vel;
    Color color;
    float radius;
    float life;
    float maxLife;
    bool active;
} Particle;

typedef struct {
    Vector2 pos;
    char text[32];
    Color color;
    float life;
    float maxLife;
    bool active;
} ScorePopup;

typedef struct {
    bool initialized;
    Sound sfxFood;
    Sound sfxBonus;
    Sound sfxPowerUp;
    Sound sfxLevelUp;
    Sound sfxGameOver;
    Sound sfxVictory;
    Sound sfxClick;
    Sound sfxPause;
    Music bgMusic;
    unsigned char *musicWavData;
    bool musicLoaded;
} GameAudio;

typedef struct {
    /* Snake grid state (preserving original coordinate model) */
    int x;
    int y;
    int prevX;
    int prevY;
    int tailX[MAX_TAIL];
    int tailY[MAX_TAIL];
    int prevTailX[MAX_TAIL];
    int prevTailY[MAX_TAIL];
    int tailLength;

    Direction direction;
    Direction dirQueue[MAX_DIR_QUEUE];
    int dirQueueCount;

    /* Timing and speed */
    int baseSpeedMs;
    float moveTimer;
    float moveInterval;
    float moveProgress;

    /* Food and power-ups */
    int foodX;
    int foodY;
    FoodType foodType;
    float foodPulse;

    int powerUpX;
    int powerUpY;
    PowerUpType mapPowerUp;
    float powerUpMapTimer;

    PowerUpType activeBuff;
    float activeBuffTimer;
    float activeBuffDuration;
    bool doubleScoreActive;
    float doubleScoreTimer;
    bool invincibleActive;
    float invincibleTimer;
    float speedModMultiplier;
    float speedModTimer;

    /* Obstacles */
    int obstacles[GRID_HEIGHT][GRID_WIDTH];

    /* Progression & scoring */
    int score;
    int highScore;
    int level;
    int foodsEaten;
    bool gameOver;
    bool victory;
    GameMode mode;
    float timeRemaining;

    /* Screen & transition management */
    ScreenState currentScreen;
    ScreenState targetScreen;
    bool transitioning;
    float transitionAlpha;
    bool transitionFadingOut;
    bool shouldExit;

    /* Animations & juice */
    float globalTime;
    float levelBannerTimer;
    float shakeTimer;
    float eatAnimTimer;
    float endScreenTimer;

    Particle particles[MAX_PARTICLES];
    ScorePopup popups[MAX_POPUPS];

    /* Persistence & audio */
    GameSettings settings;
    HighScoreEntry leaderboard[MAX_HIGH_SCORES];
    GameAudio audio;
} GameState;

void Game_Init(GameState *state);
void Game_Shutdown(GameState *state);
void Game_StartNewRun(GameState *state, GameMode mode);
void Game_Update(GameState *state, float dt);

void Game_RequestScreen(GameState *state, ScreenState nextScreen);
void Game_SetDifficulty(GameState *state, Difficulty diff);
void Game_Steer(GameState *state, Direction dir);
void Game_TogglePause(GameState *state);
void Game_CycleDifficulty(GameState *state);
void Game_CycleTheme(GameState *state);
const char *Game_GetDifficultyName(Difficulty diff);
const char *Game_GetModeName(GameMode mode);
const char *Game_GetThemeName(ThemeId theme);
const char *Game_GetPowerUpName(PowerUpType type);

int Game_Occupied(const GameState *state, int px, int py);
void Game_GenerateFood(GameState *state);
void Game_GenerateObstacles(GameState *state);

void Game_SpawnParticles(GameState *state, Vector2 pos, Color color, int count);
void Game_SpawnPopup(GameState *state, Vector2 pos, const char *text, Color color);

void Game_LoadData(GameState *state);
void Game_SaveData(const GameState *state);

void Game_PlayClick(GameState *state);

#endif
