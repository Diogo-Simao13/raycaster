#include "raylib.h"
#include "map.c"
#include "player.c"
#include "raycasting.c"

Texture2D wallTextures[15];
Texture2D hud;

Color darkGray = {20, 20, 20, 255};
Color mediumDarkGray = {40, 40, 40, 255};

int main() {
    InitWindow(1920, 1080, "Raycaster");
    SetTargetFPS(30);
    ToggleFullscreen();

    wallTextures[1] = LoadTexture("wall1.png");
    wallTextures[2] = LoadTexture("wall2.png");
    wallTextures[3] = LoadTexture("wall3.png");
    wallTextures[4] = LoadTexture("wall4.png");
    wallTextures[5] = LoadTexture("wall5.png");
    wallTextures[6] = LoadTexture("wall6.png");
    wallTextures[7] = LoadTexture("wall7.png");
    wallTextures[8] = LoadTexture("wall8.png");
    wallTextures[9] = LoadTexture("wall9.png");
    wallTextures[10] = LoadTexture("wall10.png");
    wallTextures[11] = LoadTexture("wall11.png");
    wallTextures[12] = LoadTexture("wall12.png");
    wallTextures[13] = LoadTexture("wall13.png");
    wallTextures[14] = LoadTexture("door.png");
    hud = LoadTexture("hud.png");

    while(!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(mediumDarkGray);
        DrawRectangle(0, 0, 1920, 400, darkGray);
        updatePlayer();
        rays();
        projection();
        DrawTexture(hud, 0, 0, WHITE);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}