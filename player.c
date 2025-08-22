#include <math.h>

#ifndef PI
#define PI 3.14159265358979323846
#endif

#define TILE_SIZE 16
#define RAY_LENGTH 10

struct jogador {
    float x;
    float y;
    float angle;
    float speed;
};

struct jogador Player = {540, 1180, 0, 5.7f};

int isWall(float x, float y) {
    int mapX = (int)(x / TILE_SIZE);
    int mapY = (int)(y / TILE_SIZE);

    return (map[mapY][mapX] != 0 && map[mapY][mapX] != 15);
}

int doors(float x, float y) {
    int mapX = (int)(x / TILE_SIZE);
    int mapY = (int)(y / TILE_SIZE);

    return (map[mapY][mapX] == 14);
}
int doors_close(float x, float y) {
    int mapX = (int)(x / TILE_SIZE);
    int mapY = (int)(y / TILE_SIZE);

    return (map[mapY][mapX] == 15);
}

void updatePlayer() {
    float rad = Player.angle * (PI / 180.0f);

    float frontX = Player.x + cosf(rad) * RAY_LENGTH;
    float frontY = Player.y + sinf(rad) * RAY_LENGTH;

    float frontXdoor = Player.x + cosf(rad) * 10;
    float frontYdoor = Player.y + sinf(rad) * 10;

    float backX = Player.x - cosf(rad) * RAY_LENGTH;
    float backY = Player.y - sinf(rad) * RAY_LENGTH;

    if (IsKeyDown(KEY_W)) {
        if (!isWall(frontX, frontY)) {
            Player.x += cosf(rad) * Player.speed;
            Player.y += sinf(rad) * Player.speed;
        }
    }

    if (IsKeyDown(KEY_S)) {
        if (!isWall(backX, backY)) {
            Player.x -= cosf(rad) * Player.speed;
            Player.y -= sinf(rad) * Player.speed;
        }
    }

    if (IsKeyDown(KEY_D)) Player.angle += 3.49f;
    if (IsKeyDown(KEY_A)) Player.angle -= 3.49f;
    if(IsKeyDown(KEY_LEFT_SHIFT)) Player.speed = 8.0f;
    else Player.speed = 5.7f;

    if (IsKeyPressed(KEY_SPACE)) {
    int mapX = (int)(frontXdoor / TILE_SIZE);
    int mapY = (int)(frontYdoor / TILE_SIZE);
    if (mapX >= 0 && mapX < 80 && mapY >= 0 && mapY < 80) {
        if (doors(frontXdoor, frontYdoor)) {
            map[mapY][mapX] = 15; 
        } else if (doors_close(frontXdoor, frontYdoor)) {
            map[mapY][mapX] = 14;
        }
    }
}
}
