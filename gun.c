#include "raylib.h"

#define GUN_FRAMES 3

static Texture2D gunFrames[GUN_FRAMES];
static int currentFrame = 0;
static float frameTime = 0.0f;
static float timePerFrame = 0.1f;
static bool initialized = false;

void LoadGunTextures(void) {
    gunFrames[0] = LoadTexture("gun1.png");
    gunFrames[1] = LoadTexture("gun2.png");
    gunFrames[2] = LoadTexture("gun3.png");
    gunFrames[3] = LoadTexture("gun4.png");
    gunFrames[4] = LoadTexture("gun5.png");
    initialized = true;
}

void UnloadGunTextures(void) {
    for (int i = 0; i < GUN_FRAMES; i++) {
        UnloadTexture(gunFrames[i]);
    }
    initialized = false;
}

void DrawGun(bool animacao, int x, int y) {
    if (!initialized) LoadGunTextures();

    if (animacao) {
        frameTime += GetFrameTime();
        if (frameTime >= timePerFrame) {
            currentFrame = (currentFrame + 1) % GUN_FRAMES;
            frameTime = 0.0f;
        }
    } else {
        currentFrame = 0;
    }

    DrawTexture(gunFrames[currentFrame], x, y, WHITE);
}