#include "game.h"
#include "graphics.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

#define SAMPLE_RATE 22050
#define SAVE_FILE "snake_save.dat"
#define HIGHSCORE_FILE "highscore.txt"

/* -------------------------------------------------------------------------- */
/* Procedural WAV & Audio Synthesis                                           */
/* -------------------------------------------------------------------------- */

static void WriteLe16(unsigned char *p, unsigned short v)
{
    p[0] = (unsigned char)(v & 0xFF);
    p[1] = (unsigned char)((v >> 8) & 0xFF);
}

static void WriteLe32(unsigned char *p, unsigned int v)
{
    p[0] = (unsigned char)(v & 0xFF);
    p[1] = (unsigned char)((v >> 8) & 0xFF);
    p[2] = (unsigned char)((v >> 16) & 0xFF);
    p[3] = (unsigned char)((v >> 24) & 0xFF);
}

static unsigned char *BuildWavBuffer(const short *samples, int frameCount, int *outSize)
{
    int dataBytes = frameCount * 2;
    int totalBytes = 44 + dataBytes;
    unsigned char *buf = (unsigned char *)malloc((size_t)totalBytes);
    if (!buf) return NULL;

    memcpy(buf + 0, "RIFF", 4);
    WriteLe32(buf + 4, (unsigned int)(totalBytes - 8));
    memcpy(buf + 8, "WAVE", 4);
    memcpy(buf + 12, "fmt ", 4);
    WriteLe32(buf + 16, 16);             /* PCM chunk size */
    WriteLe16(buf + 20, 1);              /* PCM format */
    WriteLe16(buf + 22, 1);              /* Mono */
    WriteLe32(buf + 24, SAMPLE_RATE);    /* Sample rate */
    WriteLe32(buf + 28, SAMPLE_RATE * 2);/* Byte rate */
    WriteLe16(buf + 32, 2);              /* Block align */
    WriteLe16(buf + 34, 16);             /* Bits per sample */
    memcpy(buf + 36, "data", 4);
    WriteLe32(buf + 40, (unsigned int)dataBytes);
    memcpy(buf + 44, samples, (size_t)dataBytes);

    *outSize = totalBytes;
    return buf;
}

static Sound SynthSweepSound(float startFreq, float endFreq, float durationSec, float volume, int waveType)
{
    int frames = (int)(SAMPLE_RATE * durationSec);
    short *samples = (short *)calloc((size_t)frames, sizeof(short));
    Sound snd = {0};
    if (!samples) return snd;

    double phase = 0.0;
    for (int i = 0; i < frames; i++) {
        float t = (float)i / (float)frames;
        float freq = startFreq + (endFreq - startFreq) * t;
        phase += 2.0 * M_PI * freq / SAMPLE_RATE;

        float raw = 0.0f;
        if (waveType == 0) {
            raw = sinf((float)phase);
        } else if (waveType == 1) {
            raw = (sinf((float)phase) >= 0.0f) ? 0.65f : -0.65f;
        } else {
            float frac = (float)fmod(phase / (2.0 * M_PI), 1.0);
            raw = 2.0f * frac - 1.0f;
        }

        float env = (1.0f - t);
        if (t < 0.05f) env *= (t / 0.05f);
        samples[i] = (short)(raw * env * volume * 32000.0f);
    }

    int wavSize = 0;
    unsigned char *wav = BuildWavBuffer(samples, frames, &wavSize);
    free(samples);
    if (wav) {
        Wave w = LoadWaveFromMemory(".wav", wav, wavSize);
        snd = LoadSoundFromWave(w);
        UnloadWave(w);
        free(wav);
    }
    return snd;
}

static Sound SynthSequenceSound(const float *freqs, int count, float noteDur, float volume)
{
    int framesPerNote = (int)(SAMPLE_RATE * noteDur);
    int totalFrames = framesPerNote * count;
    short *samples = (short *)calloc((size_t)totalFrames, sizeof(short));
    Sound snd = {0};
    if (!samples) return snd;

    double phase = 0.0;
    for (int n = 0; n < count; n++) {
        for (int i = 0; i < framesPerNote; i++) {
            float t = (float)i / (float)framesPerNote;
            phase += 2.0 * M_PI * freqs[n] / SAMPLE_RATE;
            float s = sinf((float)phase) + 0.35f * sinf((float)(phase * 2.0));
            float env = (1.0f - t * 0.85f);
            if (t < 0.06f) env *= (t / 0.06f);
            samples[n * framesPerNote + i] = (short)(s * 0.7f * env * volume * 32000.0f);
        }
    }

    int wavSize = 0;
    unsigned char *wav = BuildWavBuffer(samples, totalFrames, &wavSize);
    free(samples);
    if (wav) {
        Wave w = LoadWaveFromMemory(".wav", wav, wavSize);
        snd = LoadSoundFromWave(w);
        UnloadWave(w);
        free(wav);
    }
    return snd;
}

static void InitProceduralAudio(GameState *state)
{
    if (!IsAudioDeviceReady()) return;

    const float foodNotes[2]    = { 523.25f, 783.99f };
    const float bonusNotes[3]   = { 587.33f, 783.99f, 1046.50f };
    const float levelNotes[4]   = { 440.00f, 554.37f, 659.25f, 880.00f };
    const float victoryNotes[6] = { 523.25f, 659.25f, 783.99f, 1046.50f, 987.77f, 1318.51f };
    const float pauseNotes[2]   = { 440.00f, 330.00f };

    state->audio.sfxFood     = SynthSequenceSound(foodNotes, 2, 0.055f, 0.42f);
    state->audio.sfxBonus    = SynthSequenceSound(bonusNotes, 3, 0.065f, 0.48f);
    state->audio.sfxPowerUp  = SynthSweepSound(360.0f, 1120.0f, 0.24f, 0.45f, 2);
    state->audio.sfxLevelUp  = SynthSequenceSound(levelNotes, 4, 0.095f, 0.50f);
    state->audio.sfxGameOver = SynthSweepSound(420.0f, 95.0f, 0.55f, 0.50f, 1);
    state->audio.sfxVictory  = SynthSequenceSound(victoryNotes, 6, 0.11f, 0.52f);
    state->audio.sfxClick    = SynthSweepSound(760.0f, 980.0f, 0.04f, 0.30f, 0);
    state->audio.sfxPause    = SynthSequenceSound(pauseNotes, 2, 0.06f, 0.35f);

    /* Generate a 6.4-second seamless synthwave arcade loop */
    const float bassPattern[16] = {
        110.0f, 110.0f, 130.81f, 110.0f,
        98.00f, 98.00f, 110.00f, 130.81f,
        87.31f, 87.31f, 98.00f,  87.31f,
        98.00f, 110.00f, 130.81f, 146.83f
    };
    const float arpPattern[16] = {
        440.0f, 523.25f, 659.25f, 523.25f,
        392.0f, 493.88f, 587.33f, 493.88f,
        349.23f, 440.0f, 523.25f, 440.0f,
        392.0f, 493.88f, 659.25f, 587.33f
    };

    float stepDur = 0.20f;
    int stepFrames = (int)(SAMPLE_RATE * stepDur);
    int totalFrames = stepFrames * 32;
    short *musicSamples = (short *)calloc((size_t)totalFrames, sizeof(short));
    if (musicSamples) {
        double pBass = 0.0;
        double pArp = 0.0;
        for (int step = 0; step < 32; step++) {
            float fBass = bassPattern[step % 16];
            float fArp  = arpPattern[step % 16];
            for (int i = 0; i < stepFrames; i++) {
                float t = (float)i / (float)stepFrames;
                pBass += 2.0 * M_PI * fBass / SAMPLE_RATE;
                pArp  += 2.0 * M_PI * fArp  / SAMPLE_RATE;

                float bassEnv = 0.85f - 0.55f * t;
                float arpEnv  = (1.0f - t) * (t < 0.08f ? t / 0.08f : 1.0f);

                float bass = sinf((float)pBass) * 0.55f + 0.20f * sinf((float)(pBass * 2.0));
                float arp  = sinf((float)pArp) * 0.45f;
                float mix  = (bass * bassEnv * 0.22f) + (arp * arpEnv * 0.14f);
                musicSamples[step * stepFrames + i] = (short)(mix * 32000.0f);
            }
        }
        int wavSize = 0;
        state->audio.musicWavData = BuildWavBuffer(musicSamples, totalFrames, &wavSize);
        free(musicSamples);
        if (state->audio.musicWavData) {
            state->audio.bgMusic = LoadMusicStreamFromMemory(".wav", state->audio.musicWavData, wavSize);
            state->audio.bgMusic.looping = true;
            state->audio.musicLoaded = true;
            SetMusicVolume(state->audio.bgMusic, 0.55f);
            if (state->settings.musicEnabled) {
                PlayMusicStream(state->audio.bgMusic);
            }
        }
    }
    state->audio.initialized = true;
}

static void PlaySfx(const GameState *state, Sound snd)
{
    if (state->audio.initialized && state->settings.soundEnabled && snd.frameCount > 0) {
        PlaySound(snd);
    }
}

static void UpdateAudioState(GameState *state)
{
    if (!state->audio.initialized || !state->audio.musicLoaded) return;

    if (state->settings.musicEnabled) {
        if (!IsMusicStreamPlaying(state->audio.bgMusic)) {
            ResumeMusicStream(state->audio.bgMusic);
            if (!IsMusicStreamPlaying(state->audio.bgMusic)) {
                PlayMusicStream(state->audio.bgMusic);
            }
        }
        UpdateMusicStream(state->audio.bgMusic);
    } else if (IsMusicStreamPlaying(state->audio.bgMusic)) {
        PauseMusicStream(state->audio.bgMusic);
    }
}

void Game_PlayClick(GameState *state)
{
    PlaySfx(state, state->audio.sfxClick);
}

/* -------------------------------------------------------------------------- */
/* Persistence (highscore.txt + snake_save.dat)                               */
/* -------------------------------------------------------------------------- */

static void RecordHighScoreEntry(GameState *state)
{
    if (state->score <= 0) return;
    if (state->score > state->highScore) {
        state->highScore = state->score;
    }

    HighScoreEntry entry;
    entry.score = state->score;
    entry.level = state->level;
    entry.mode = state->mode;
    entry.difficulty = state->settings.difficulty;

    for (int i = 0; i < MAX_HIGH_SCORES; i++) {
        if (entry.score > state->leaderboard[i].score) {
            for (int j = MAX_HIGH_SCORES - 1; j > i; j--) {
                state->leaderboard[j] = state->leaderboard[j - 1];
            }
            state->leaderboard[i] = entry;
            break;
        }
    }
}

void Game_LoadData(GameState *state)
{
    FILE *hsFile = fopen(HIGHSCORE_FILE, "r");
    if (hsFile != NULL) {
        int val = 0;
        if (fscanf(hsFile, "%d", &val) == 1 && val >= 0) {
            state->highScore = val;
        }
        fclose(hsFile);
    }

    FILE *saveFile = fopen(SAVE_FILE, "r");
    if (saveFile != NULL) {
        int music = 1, sound = 1, diff = 2, theme = 0, lastMode = 0, best = 0;
        if (fscanf(saveFile, "MUSIC=%d\nSOUND=%d\nDIFF=%d\nTHEME=%d\nMODE=%d\nBEST=%d\n",
                   &music, &sound, &diff, &theme, &lastMode, &best) == 6) {
            state->settings.musicEnabled = (music != 0);
            state->settings.soundEnabled = (sound != 0);
            if (diff >= DIFF_EASY && diff <= DIFF_HARD) {
                state->settings.difficulty = (Difficulty)diff;
            }
            if (theme >= 0 && theme < THEME_COUNT) {
                state->settings.theme = (ThemeId)theme;
            }
            if (lastMode >= 0 && lastMode < MODE_COUNT) {
                state->settings.lastMode = (GameMode)lastMode;
            }
            if (best > state->highScore) {
                state->highScore = best;
            }
        }
        for (int i = 0; i < MAX_HIGH_SCORES; i++) {
            int sc = 0, lv = 1, md = 0, df = 2;
            if (fscanf(saveFile, "TOP=%d %d %d %d\n", &sc, &lv, &md, &df) == 4) {
                state->leaderboard[i].score = sc;
                state->leaderboard[i].level = lv;
                state->leaderboard[i].mode = (md >= 0 && md < MODE_COUNT) ? (GameMode)md : MODE_CLASSIC;
                state->leaderboard[i].difficulty = (df >= DIFF_EASY && df <= DIFF_HARD) ? (Difficulty)df : DIFF_MEDIUM;
                if (sc > state->highScore) state->highScore = sc;
            }
        }
        fclose(saveFile);
    }
}

void Game_SaveData(const GameState *state)
{
    FILE *hsFile = fopen(HIGHSCORE_FILE, "w");
    if (hsFile != NULL) {
        fprintf(hsFile, "%d", state->highScore);
        fclose(hsFile);
    }

    FILE *saveFile = fopen(SAVE_FILE, "w");
    if (saveFile != NULL) {
        fprintf(saveFile, "MUSIC=%d\nSOUND=%d\nDIFF=%d\nTHEME=%d\nMODE=%d\nBEST=%d\n",
                state->settings.musicEnabled ? 1 : 0,
                state->settings.soundEnabled ? 1 : 0,
                (int)state->settings.difficulty,
                (int)state->settings.theme,
                (int)state->settings.lastMode,
                state->highScore);
        for (int i = 0; i < MAX_HIGH_SCORES; i++) {
            fprintf(saveFile, "TOP=%d %d %d %d\n",
                    state->leaderboard[i].score,
                    state->leaderboard[i].level,
                    (int)state->leaderboard[i].mode,
                    (int)state->leaderboard[i].difficulty);
        }
        fclose(saveFile);
    }
}

/* -------------------------------------------------------------------------- */
/* Particles & Floating Score Popups                                          */
/* -------------------------------------------------------------------------- */

void Game_SpawnParticles(GameState *state, Vector2 pos, Color color, int count)
{
    int spawned = 0;
    for (int i = 0; i < MAX_PARTICLES && spawned < count; i++) {
        if (!state->particles[i].active) {
            float angle = ((float)(rand() % 360)) * ((float)M_PI / 180.0f);
            float speed = 60.0f + (float)(rand() % 190);
            state->particles[i].pos = pos;
            state->particles[i].vel = (Vector2){ cosf(angle) * speed, sinf(angle) * speed };
            state->particles[i].color = color;
            state->particles[i].radius = 3.0f + (float)(rand() % 5);
            state->particles[i].maxLife = 0.45f + (float)(rand() % 35) / 100.0f;
            state->particles[i].life = state->particles[i].maxLife;
            state->particles[i].active = true;
            spawned++;
        }
    }
}

void Game_SpawnPopup(GameState *state, Vector2 pos, const char *text, Color color)
{
    for (int i = 0; i < MAX_POPUPS; i++) {
        if (!state->popups[i].active) {
            state->popups[i].pos = pos;
            snprintf(state->popups[i].text, sizeof(state->popups[i].text), "%s", text);
            state->popups[i].color = color;
            state->popups[i].maxLife = 0.95f;
            state->popups[i].life = 0.95f;
            state->popups[i].active = true;
            return;
        }
    }
}

static void UpdateEffects(GameState *state, float dt)
{
    for (int i = 0; i < MAX_PARTICLES; i++) {
        Particle *p = &state->particles[i];
        if (!p->active) continue;
        p->pos.x += p->vel.x * dt;
        p->pos.y += p->vel.y * dt;
        p->vel.x *= (1.0f - 2.5f * dt);
        p->vel.y *= (1.0f - 2.5f * dt);
        p->life -= dt;
        if (p->life <= 0.0f) p->active = false;
    }

    for (int i = 0; i < MAX_POPUPS; i++) {
        ScorePopup *sp = &state->popups[i];
        if (!sp->active) continue;
        sp->pos.y -= 42.0f * dt;
        sp->life -= dt;
        if (sp->life <= 0.0f) sp->active = false;
    }
}

/* -------------------------------------------------------------------------- */
/* Core Game Lifecycle & Logic                                                */
/* -------------------------------------------------------------------------- */

static void Game_ApplyDifficultySpeed(GameState *state)
{
    switch (state->settings.difficulty) {
        case DIFF_EASY:   state->baseSpeedMs = 150; break;
        case DIFF_MEDIUM: state->baseSpeedMs = 100; break;
        case DIFF_HARD:   state->baseSpeedMs = 65;  break;
        default:          state->baseSpeedMs = 100; break;
    }
}

static int ComputeLevelSpeedMs(const GameState *state)
{
    int step = 8;
    if (state->settings.difficulty == DIFF_EASY)   step = 5;
    if (state->settings.difficulty == DIFF_MEDIUM) step = 8;
    if (state->settings.difficulty == DIFF_HARD)   step = 10;

    int extraSteps = (state->mode == MODE_SURVIVAL)
        ? (state->foodsEaten / 3)
        : (state->level - 1);

    int ms = state->baseSpeedMs - extraSteps * step;
    if (ms < 35) ms = 35;
    return ms;
}

static void RefreshMoveInterval(GameState *state)
{
    int ms = ComputeLevelSpeedMs(state);
    float baseSec = (float)ms / 1000.0f;
    if (state->speedModTimer > 0.0f && state->speedModMultiplier > 0.0f) {
        state->moveInterval = baseSec / state->speedModMultiplier;
    } else {
        state->moveInterval = baseSec;
    }
    if (state->moveInterval < 0.024f) state->moveInterval = 0.024f;
}

void Game_Init(GameState *state)
{
    memset(state, 0, sizeof(*state));
    srand((unsigned int)time(NULL));

    state->settings.musicEnabled = true;
    state->settings.soundEnabled = true;
    state->settings.difficulty = DIFF_MEDIUM;
    state->settings.theme = THEME_CYBER_NEON;
    state->settings.lastMode = MODE_CLASSIC;

    Game_LoadData(state);
    Game_ApplyDifficultySpeed(state);
    InitProceduralAudio(state);

    state->currentScreen = SCREEN_WELCOME;
    state->targetScreen = SCREEN_WELCOME;
    state->transitioning = false;
    state->transitionAlpha = 0.0f;
}

void Game_Shutdown(GameState *state)
{
    Game_SaveData(state);
    if (state->audio.initialized) {
        if (state->audio.musicLoaded) {
            StopMusicStream(state->audio.bgMusic);
            UnloadMusicStream(state->audio.bgMusic);
            free(state->audio.musicWavData);
        }
        UnloadSound(state->audio.sfxFood);
        UnloadSound(state->audio.sfxBonus);
        UnloadSound(state->audio.sfxPowerUp);
        UnloadSound(state->audio.sfxLevelUp);
        UnloadSound(state->audio.sfxGameOver);
        UnloadSound(state->audio.sfxVictory);
        UnloadSound(state->audio.sfxClick);
        UnloadSound(state->audio.sfxPause);
        state->audio.initialized = false;
    }
}

void Game_RequestScreen(GameState *state, ScreenState nextScreen)
{
    if (state->transitioning && state->targetScreen == nextScreen) return;
    if (state->currentScreen == nextScreen && !state->transitioning) return;
    state->targetScreen = nextScreen;
    state->transitioning = true;
    state->transitionFadingOut = true;
}

void Game_SetDifficulty(GameState *state, Difficulty diff)
{
    state->settings.difficulty = diff;
    Game_ApplyDifficultySpeed(state);
    RefreshMoveInterval(state);
}

void Game_CycleDifficulty(GameState *state)
{
    Difficulty next = (Difficulty)((state->settings.difficulty % 3) + 1);
    Game_SetDifficulty(state, next);
}

void Game_CycleTheme(GameState *state)
{
    state->settings.theme = (ThemeId)((state->settings.theme + 1) % THEME_COUNT);
}

static bool IsOppositeDir(Direction a, Direction b);
static void EnqueueDirection(GameState *state, Direction next);

void Game_Steer(GameState *state, Direction dir)
{
    if (!state || state->currentScreen != SCREEN_PLAYING || state->gameOver || state->victory)
        return;
    EnqueueDirection(state, dir);
}

void Game_TogglePause(GameState *state)
{
    if (state->currentScreen == SCREEN_PLAYING && !state->gameOver) {
        PlaySfx(state, state->audio.sfxPause);
        state->currentScreen = SCREEN_PAUSED;
        state->targetScreen = SCREEN_PAUSED;
    } else if (state->currentScreen == SCREEN_PAUSED) {
        PlaySfx(state, state->audio.sfxPause);
        state->currentScreen = SCREEN_PLAYING;
        state->targetScreen = SCREEN_PLAYING;
    }
}

const char *Game_GetDifficultyName(Difficulty diff)
{
    switch (diff) {
        case DIFF_EASY:   return "EASY";
        case DIFF_MEDIUM: return "MEDIUM";
        case DIFF_HARD:   return "HARD";
        default:          return "MEDIUM";
    }
}

const char *Game_GetModeName(GameMode mode)
{
    switch (mode) {
        case MODE_CLASSIC:        return "CLASSIC";
        case MODE_TIME_CHALLENGE: return "TIME CHALLENGE";
        case MODE_OBSTACLE:       return "OBSTACLE";
        case MODE_SURVIVAL:       return "SURVIVAL";
        default:                  return "CLASSIC";
    }
}

const char *Game_GetThemeName(ThemeId theme)
{
    switch (theme) {
        case THEME_CYBER_NEON:   return "CYBER NEON";
        case THEME_SYNTHWAVE:    return "SYNTHWAVE";
        case THEME_TOXIC_PLASMA: return "TOXIC PLASMA";
        default:                 return "CYBER NEON";
    }
}

const char *Game_GetPowerUpName(PowerUpType type)
{
    switch (type) {
        case POWERUP_SPEED_BOOST:   return "SPEED BOOST";
        case POWERUP_SLOW_MOTION:   return "SLOW MOTION";
        case POWERUP_DOUBLE_SCORE:  return "2X SCORE";
        case POWERUP_BONUS_FOOD:    return "MEGA FEAST";
        case POWERUP_INVINCIBILITY: return "SHIELD";
        default:                    return "NONE";
    }
}

static bool IsNearSnakeHead(const GameState *state, int px, int py)
{
    int dx = abs(px - state->x);
    int dy = abs(py - state->y);
    return (dx <= 3 && dy <= 3);
}

int Game_Occupied(const GameState *state, int px, int py)
{
    if (px < 0 || px >= GRID_WIDTH || py < 0 || py >= GRID_HEIGHT)
        return 1;
    if (px == state->x && py == state->y)
        return 1;
    if (state->obstacles[py][px])
        return 1;
    if (px == state->foodX && py == state->foodY)
        return 1;
    if (state->mapPowerUp != POWERUP_NONE && px == state->powerUpX && py == state->powerUpY)
        return 1;
    for (int i = 0; i < state->tailLength; i++) {
        if (state->tailX[i] == px && state->tailY[i] == py)
            return 1;
    }
    return 0;
}

void Game_GenerateFood(GameState *state)
{
    int attempts = 0;
    do {
        state->foodX = rand() % GRID_WIDTH;
        state->foodY = rand() % GRID_HEIGHT;
        attempts++;
    } while (Game_Occupied(state, state->foodX, state->foodY) && attempts < 1000);

    state->foodType = (rand() % 5 == 0) ? FOOD_BONUS : FOOD_NORMAL;
}

static void SpawnMapPowerUp(GameState *state)
{
    int attempts = 0;
    int px = 0, py = 0;
    do {
        px = rand() % GRID_WIDTH;
        py = rand() % GRID_HEIGHT;
        attempts++;
    } while (Game_Occupied(state, px, py) && attempts < 1000);

    if (attempts < 1000) {
        state->powerUpX = px;
        state->powerUpY = py;
        state->mapPowerUp = (PowerUpType)(1 + (rand() % 5));
        state->powerUpMapTimer = 11.0f;
    }
}

static void AddRandomObstacles(GameState *state, int count)
{
    int placed = 0;
    int attempts = 0;
    while (placed < count && attempts < 1000) {
        int ox = rand() % GRID_WIDTH;
        int oy = rand() % GRID_HEIGHT;
        attempts++;
        if (!Game_Occupied(state, ox, oy) && !IsNearSnakeHead(state, ox, oy)) {
            state->obstacles[oy][ox] = 1;
            placed++;
        }
    }
}

void Game_GenerateObstacles(GameState *state)
{
    for (int i = 0; i < GRID_HEIGHT; i++) {
        for (int j = 0; j < GRID_WIDTH; j++) {
            state->obstacles[i][j] = 0;
        }
    }

    int number = 0;
    switch (state->mode) {
        case MODE_CLASSIC:        number = (state->level - 1) * 3; break;
        case MODE_TIME_CHALLENGE: number = (state->level - 1) * 2; break;
        case MODE_OBSTACLE:       number = 8 + (state->level - 1) * 4; break;
        case MODE_SURVIVAL:       number = 4 + (state->level - 1) * 3; break;
        default:                  number = (state->level - 1) * 3; break;
    }
    AddRandomObstacles(state, number);
}

void Game_StartNewRun(GameState *state, GameMode mode)
{
    state->mode = mode;
    state->settings.lastMode = mode;

    state->x = GRID_WIDTH / 2;
    state->y = GRID_HEIGHT / 2;
    state->prevX = state->x;
    state->prevY = state->y;

    state->score = 0;
    state->tailLength = 2;
    state->level = 1;
    state->foodsEaten = 0;
    state->gameOver = false;
    state->victory = false;
    state->timeRemaining = (mode == MODE_TIME_CHALLENGE) ? 90.0f : 0.0f;

    state->direction = DIR_RIGHT;
    state->dirQueueCount = 0;

    state->mapPowerUp = POWERUP_NONE;
    state->powerUpMapTimer = 0.0f;
    state->activeBuff = POWERUP_NONE;
    state->activeBuffTimer = 0.0f;
    state->activeBuffDuration = 1.0f;
    state->doubleScoreActive = false;
    state->doubleScoreTimer = 0.0f;
    state->invincibleActive = false;
    state->invincibleTimer = 0.0f;
    state->speedModMultiplier = 1.0f;
    state->speedModTimer = 0.0f;

    state->levelBannerTimer = 1.6f;
    state->shakeTimer = 0.0f;
    state->eatAnimTimer = 0.0f;
    state->endScreenTimer = 0.0f;

    for (int i = 0; i < MAX_PARTICLES; i++) state->particles[i].active = false;
    for (int i = 0; i < MAX_POPUPS; i++) state->popups[i].active = false;

    Game_ApplyDifficultySpeed(state);
    RefreshMoveInterval(state);
    state->moveTimer = 0.0f;
    state->moveProgress = 1.0f;

    for (int i = 0; i < MAX_TAIL; i++) {
        state->tailX[i] = -1;
        state->tailY[i] = -1;
        state->prevTailX[i] = -1;
        state->prevTailY[i] = -1;
    }
    for (int i = 0; i < state->tailLength; i++) {
        state->tailX[i] = state->x - (i + 1);
        state->tailY[i] = state->y;
        state->prevTailX[i] = state->tailX[i];
        state->prevTailY[i] = state->tailY[i];
    }

    state->foodX = -1;
    state->foodY = -1;
    Game_GenerateObstacles(state);
    Game_GenerateFood(state);
}

static bool IsOppositeDir(Direction a, Direction b)
{
    return (a == DIR_UP && b == DIR_DOWN) ||
           (a == DIR_DOWN && b == DIR_UP) ||
           (a == DIR_LEFT && b == DIR_RIGHT) ||
           (a == DIR_RIGHT && b == DIR_LEFT);
}

static void EnqueueDirection(GameState *state, Direction next)
{
    Direction last = (state->dirQueueCount > 0)
        ? state->dirQueue[state->dirQueueCount - 1]
        : state->direction;

    if (next == last || IsOppositeDir(last, next))
        return;
    if (state->dirQueueCount < MAX_DIR_QUEUE) {
        state->dirQueue[state->dirQueueCount++] = next;
    }
}

static void HandleGameInput(GameState *state)
{
    static Vector2 swipeStart = {0, 0};
    static bool swipeActive = false;

    if (IsKeyPressed(KEY_W) || IsKeyPressed(KEY_UP))    EnqueueDirection(state, DIR_UP);
    if (IsKeyPressed(KEY_S) || IsKeyPressed(KEY_DOWN))  EnqueueDirection(state, DIR_DOWN);
    if (IsKeyPressed(KEY_A) || IsKeyPressed(KEY_LEFT))  EnqueueDirection(state, DIR_LEFT);
    if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_RIGHT)) EnqueueDirection(state, DIR_RIGHT);

    bool hasTouch = (GetTouchPointCount() > 0);
    bool pointerDown = hasTouch || IsMouseButtonDown(MOUSE_BUTTON_LEFT);
    Vector2 pointerPos = hasTouch ? GetTouchPosition(0) : GetMousePosition();

    if (pointerDown) {
        if (!swipeActive) {
            swipeStart = pointerPos;
            swipeActive = true;
        } else {
            float dx = pointerPos.x - swipeStart.x;
            float dy = pointerPos.y - swipeStart.y;
            if (fabsf(dx) > 18.0f || fabsf(dy) > 18.0f) {
                if (fabsf(dx) > fabsf(dy)) {
                    EnqueueDirection(state, (dx > 0.0f) ? DIR_RIGHT : DIR_LEFT);
                } else {
                    EnqueueDirection(state, (dy > 0.0f) ? DIR_DOWN : DIR_UP);
                }
                swipeStart = pointerPos;
            }
        }
    } else {
        swipeActive = false;
    }

    if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_SPACE)) {
        Game_TogglePause(state);
    }
}

static void TriggerGameOver(GameState *state)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    state->gameOver = true;
    state->endScreenTimer = 0.0f;
    state->shakeTimer = 0.40f;
    Game_SpawnParticles(state, Graphics_GridToScreen(state->x, state->y), pal.foodNormal, 48);
    PlaySfx(state, state->audio.sfxGameOver);
    RecordHighScoreEntry(state);
    Game_SaveData(state);
    Game_RequestScreen(state, SCREEN_GAME_OVER);
}

static void TriggerVictory(GameState *state)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    state->victory = true;
    state->endScreenTimer = 0.0f;
    Game_SpawnParticles(state, Graphics_GridToScreen(state->x, state->y), pal.primary, 60);
    PlaySfx(state, state->audio.sfxVictory);
    RecordHighScoreEntry(state);
    Game_SaveData(state);
    Game_RequestScreen(state, SCREEN_VICTORY);
}

static void MoveSnakeStep(GameState *state)
{
    if (state->dirQueueCount > 0) {
        state->direction = state->dirQueue[0];
        for (int i = 1; i < state->dirQueueCount; i++) {
            state->dirQueue[i - 1] = state->dirQueue[i];
        }
        state->dirQueueCount--;
    }

    state->prevX = state->x;
    state->prevY = state->y;
    for (int i = 0; i < state->tailLength; i++) {
        state->prevTailX[i] = state->tailX[i];
        state->prevTailY[i] = state->tailY[i];
    }

    for (int i = state->tailLength - 1; i > 0; i--) {
        state->tailX[i] = state->tailX[i - 1];
        state->tailY[i] = state->tailY[i - 1];
    }
    if (state->tailLength > 0) {
        state->tailX[0] = state->x;
        state->tailY[0] = state->y;
    }

    switch (state->direction) {
        case DIR_UP:    state->y--; break;
        case DIR_DOWN:  state->y++; break;
        case DIR_LEFT:  state->x--; break;
        case DIR_RIGHT: state->x++; break;
        default: break;
    }

    if (state->invincibleActive) {
        if (state->x < 0) state->x = GRID_WIDTH - 1;
        else if (state->x >= GRID_WIDTH) state->x = 0;
        if (state->y < 0) state->y = GRID_HEIGHT - 1;
        else if (state->y >= GRID_HEIGHT) state->y = 0;
    }
}

static void CheckCollisionStep(GameState *state)
{
    if (!state->invincibleActive) {
        if (state->x < 0 || state->x >= GRID_WIDTH || state->y < 0 || state->y >= GRID_HEIGHT) {
            TriggerGameOver(state);
            return;
        }
        if (state->obstacles[state->y][state->x]) {
            TriggerGameOver(state);
            return;
        }
        for (int i = 0; i < state->tailLength; i++) {
            if (state->tailX[i] == state->x && state->tailY[i] == state->y) {
                TriggerGameOver(state);
                return;
            }
        }
    }
}

static void ApplyPowerUp(GameState *state, PowerUpType type)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);
    Vector2 pos = Graphics_GridToScreen(state->x, state->y);
    PlaySfx(state, state->audio.sfxPowerUp);

    switch (type) {
        case POWERUP_SPEED_BOOST:
            state->speedModMultiplier = 1.65f;
            state->speedModTimer = 6.0f;
            state->activeBuff = type;
            state->activeBuffDuration = 6.0f;
            state->activeBuffTimer = 6.0f;
            state->score += 15;
            RefreshMoveInterval(state);
            Game_SpawnParticles(state, pos, pal.accent, 28);
            Game_SpawnPopup(state, pos, "SPEED +15!", pal.accent);
            break;
        case POWERUP_SLOW_MOTION:
            state->speedModMultiplier = 0.60f;
            state->speedModTimer = 7.0f;
            state->activeBuff = type;
            state->activeBuffDuration = 7.0f;
            state->activeBuffTimer = 7.0f;
            RefreshMoveInterval(state);
            Game_SpawnParticles(state, pos, pal.secondary, 28);
            Game_SpawnPopup(state, pos, "SLOW MO!", pal.secondary);
            break;
        case POWERUP_DOUBLE_SCORE:
            state->doubleScoreActive = true;
            state->doubleScoreTimer = 10.0f;
            state->activeBuff = type;
            state->activeBuffDuration = 10.0f;
            state->activeBuffTimer = 10.0f;
            Game_SpawnParticles(state, pos, pal.foodBonus, 30);
            Game_SpawnPopup(state, pos, "2X SCORE!", pal.foodBonus);
            break;
        case POWERUP_BONUS_FOOD: {
            int bonusPts = state->doubleScoreActive ? 100 : 50;
            state->score += bonusPts;
            state->foodType = FOOD_BONUS;
            state->activeBuff = type;
            state->activeBuffDuration = 2.5f;
            state->activeBuffTimer = 2.5f;
            Game_SpawnParticles(state, pos, (Color){255, 110, 210, 255}, 34);
            Game_SpawnPopup(state, pos, TextFormat("+%d FEAST!", bonusPts), (Color){255, 110, 210, 255});
            break;
        }
        case POWERUP_INVINCIBILITY:
            state->invincibleActive = true;
            state->invincibleTimer = 7.0f;
            state->activeBuff = type;
            state->activeBuffDuration = 7.0f;
            state->activeBuffTimer = 7.0f;
            Game_SpawnParticles(state, pos, WHITE, 32);
            Game_SpawnPopup(state, pos, "SHIELD ON!", WHITE);
            break;
        default:
            break;
    }
    if (state->score > state->highScore) {
        state->highScore = state->score;
    }
}

static void CheckFoodAndPowerUpStep(GameState *state)
{
    ThemePalette pal = Graphics_GetPalette(state->settings.theme);

    if (state->mapPowerUp != POWERUP_NONE && state->x == state->powerUpX && state->y == state->powerUpY) {
        PowerUpType picked = state->mapPowerUp;
        state->mapPowerUp = POWERUP_NONE;
        ApplyPowerUp(state, picked);
    }

    if (state->x == state->foodX && state->y == state->foodY) {
        int pts = (state->foodType == FOOD_BONUS) ? 30 : 10;
        if (state->doubleScoreActive) pts *= 2;
        state->score += pts;
        if (state->score > state->highScore) {
            state->highScore = state->score;
        }

        Vector2 fPos = Graphics_GridToScreen(state->foodX, state->foodY);
        Color pCol = (state->foodType == FOOD_BONUS) ? pal.foodBonus : pal.foodNormal;
        Game_SpawnParticles(state, fPos, pCol, (state->foodType == FOOD_BONUS) ? 32 : 18);

        if (state->mode == MODE_TIME_CHALLENGE) {
            float extraTime = (state->foodType == FOOD_BONUS) ? 8.0f : 4.0f;
            state->timeRemaining += extraTime;
            Game_SpawnPopup(state, fPos, TextFormat("+%d (+%.0fs)", pts, extraTime), pCol);
        } else {
            Game_SpawnPopup(state, fPos, TextFormat("+%d", pts), pCol);
        }

        PlaySfx(state, (state->foodType == FOOD_BONUS) ? state->audio.sfxBonus : state->audio.sfxFood);

        state->foodsEaten++;
        state->eatAnimTimer = 0.25f;

        if (state->tailLength < MAX_TAIL - 1) {
            int lastIdx = state->tailLength;
            int srcX = (lastIdx > 0) ? state->prevTailX[lastIdx - 1] : state->prevX;
            int srcY = (lastIdx > 0) ? state->prevTailY[lastIdx - 1] : state->prevY;
            state->tailX[lastIdx] = srcX;
            state->tailY[lastIdx] = srcY;
            state->prevTailX[lastIdx] = srcX;
            state->prevTailY[lastIdx] = srcY;
            state->tailLength++;
        }

        if (state->foodsEaten % FOODS_PER_LEVEL == 0) {
            if (state->level < MAX_LEVEL) {
                state->level++;
                state->levelBannerTimer = 2.2f;
                PlaySfx(state, state->audio.sfxLevelUp);
                Game_SpawnParticles(state, Graphics_GridToScreen(state->x, state->y), pal.primary, 42);
                if (state->mode != MODE_SURVIVAL) {
                    Game_GenerateObstacles(state);
                } else {
                    AddRandomObstacles(state, 3);
                }
                RefreshMoveInterval(state);
            } else if (state->mode == MODE_CLASSIC || state->mode == MODE_OBSTACLE) {
                TriggerVictory(state);
                return;
            }
        } else if (state->mode == MODE_SURVIVAL && (state->foodsEaten % 3 == 0)) {
            AddRandomObstacles(state, 1);
            RefreshMoveInterval(state);
        }

        Game_GenerateFood(state);

        if (state->mapPowerUp == POWERUP_NONE && (rand() % 4 == 0)) {
            SpawnMapPowerUp(state);
        }
    }
}

void Game_Update(GameState *state, float dt)
{
    state->globalTime += dt;
    state->foodPulse += dt * 4.5f;

    UpdateAudioState(state);
    UpdateEffects(state, dt);

    if (state->transitioning) {
        float fadeSpeed = 4.5f;
        if (state->transitionFadingOut) {
            state->transitionAlpha += dt * fadeSpeed;
            if (state->transitionAlpha >= 1.0f) {
                state->transitionAlpha = 1.0f;
                state->currentScreen = state->targetScreen;
                state->transitionFadingOut = false;
            }
        } else {
            state->transitionAlpha -= dt * fadeSpeed;
            if (state->transitionAlpha <= 0.0f) {
                state->transitionAlpha = 0.0f;
                state->transitioning = false;
            }
        }
    }

    if (state->currentScreen == SCREEN_VICTORY) {
        state->endScreenTimer += dt;
        if (rand() % 18 == 0) {
            ThemePalette pal = Graphics_GetPalette(state->settings.theme);
            Vector2 burst = { (float)(200 + rand() % 880), (float)(120 + rand() % 320) };
            Color c = (rand() % 2 == 0) ? pal.primary : pal.foodBonus;
            Game_SpawnParticles(state, burst, c, 24);
        }
    } else if (state->currentScreen == SCREEN_GAME_OVER) {
        state->endScreenTimer += dt;
    }

    if (state->currentScreen != SCREEN_PLAYING || state->transitioning) return;

    HandleGameInput(state);
    if (state->currentScreen != SCREEN_PLAYING || state->gameOver || state->victory) return;

    if (state->levelBannerTimer > 0.0f) state->levelBannerTimer -= dt;
    if (state->eatAnimTimer > 0.0f)     state->eatAnimTimer -= dt;
    if (state->shakeTimer > 0.0f)       state->shakeTimer -= dt;

    if (state->mapPowerUp != POWERUP_NONE) {
        state->powerUpMapTimer -= dt;
        if (state->powerUpMapTimer <= 0.0f) {
            state->mapPowerUp = POWERUP_NONE;
        }
    }
    if (state->doubleScoreActive) {
        state->doubleScoreTimer -= dt;
        if (state->doubleScoreTimer <= 0.0f) state->doubleScoreActive = false;
    }
    if (state->invincibleActive) {
        state->invincibleTimer -= dt;
        if (state->invincibleTimer <= 0.0f) state->invincibleActive = false;
    }
    if (state->speedModTimer > 0.0f) {
        state->speedModTimer -= dt;
        if (state->speedModTimer <= 0.0f) {
            state->speedModMultiplier = 1.0f;
            RefreshMoveInterval(state);
        }
    }
    if (state->activeBuffTimer > 0.0f) {
        state->activeBuffTimer -= dt;
        if (state->activeBuffTimer <= 0.0f) {
            state->activeBuff = POWERUP_NONE;
        }
    }

    if (state->mode == MODE_TIME_CHALLENGE) {
        state->timeRemaining -= dt;
        if (state->timeRemaining <= 0.0f) {
            state->timeRemaining = 0.0f;
            TriggerGameOver(state);
            return;
        }
    }

    state->moveTimer += dt;
    while (state->moveTimer >= state->moveInterval && !state->gameOver && !state->victory) {
        state->moveTimer -= state->moveInterval;
        MoveSnakeStep(state);
        CheckCollisionStep(state);
        if (!state->gameOver) {
            CheckFoodAndPowerUpStep(state);
        }
    }
    state->moveProgress = state->moveTimer / state->moveInterval;
    if (state->moveProgress > 1.0f) state->moveProgress = 1.0f;
}
