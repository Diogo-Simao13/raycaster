#define Fov 60
#define max_rays 320

float x2;
float y2;
float current_angle;
int ray;
float line_lenght;
int mapX;
int mapY;

extern Texture2D wallTextures[15];

float distances[max_rays];
float rayAngles[max_rays];

int wallMapX[max_rays];
int wallMapY[max_rays];

float hitX[max_rays];
float hitY[max_rays];
bool hitVertical[max_rays];
float angleStep = Fov / (float)max_rays;

void DrawLineAngle(float x, float y, float angle, float lenght, Color color) {
    float rad = angle * (PI / 180);
    x2 = x + cosf(rad) * lenght;
    y2 = y + sinf(rad) * lenght;
    DrawLine((int)x, (int)y, (int)x2, (int)y2, color);
}

void rays() {

    for (ray = 0; ray < max_rays; ray++) {
        float percent = (2.0f * ray / (float)(max_rays - 1)) - 1.0f; // -1.0 a +1.0
        current_angle = Player.angle + atanf(tanf((Fov * 0.5f) * DEG2RAD) * percent) * RAD2DEG;

        rayAngles[ray] = current_angle;

        float rad = current_angle * 0.01745329251f;
        float rayDirX = cosf(rad);
        float rayDirY = sinf(rad);

        int mapX = (int)(Player.x) >> 4;
        int mapY = (int)(Player.y) >> 4;

        float posX = Player.x;
        float posY = Player.y;

        float sideDistX;
        float sideDistY;

        float deltaDistX = (rayDirX == 0) ? 1e30 : fabsf(1.0f / rayDirX);
        float deltaDistY = (rayDirY == 0) ? 1e30 : fabsf(1.0f / rayDirY);

        int stepX;
        int stepY;

        bool hit = false;
        bool vertical = false;

        if (rayDirX < 0) {
            stepX = -1;
            sideDistX = (posX - (mapX << 4)) * deltaDistX / 16.0f;
        } else {
            stepX = 1;
            sideDistX = (((mapX + 1) << 4) - posX) * deltaDistX / 16.0f;
        }

        if (rayDirY < 0) {
            stepY = -1;
            sideDistY = (posY - (mapY << 4)) * deltaDistY / 16.0f;
        } else {
            stepY = 1;
            sideDistY = (((mapY + 1) << 4) - posY) * deltaDistY / 16.0f;
        }

        while (!hit) {
            if (sideDistX < sideDistY) {
                sideDistX += deltaDistX;
                mapX += stepX;
                vertical = true;
            } else {
                sideDistY += deltaDistY;
                mapY += stepY;
                vertical = false;
            }

            if (map[mapY][mapX] != 0  && map[mapY][mapX] != 15) {
                hit = true;
            }
        }

        wallMapX[ray] = mapX;
        wallMapY[ray] = mapY;
        hitVertical[ray] = vertical;

        float distance;
        if (vertical) {
            distance = (sideDistX - deltaDistX) * 16.0f;
            hitX[ray] = Player.x + rayDirX * distance;
            hitY[ray] = Player.y + rayDirY * distance;
        } else {
            distance = (sideDistY - deltaDistY) * 16.0f;
            hitX[ray] = Player.x + rayDirX * distance;
            hitY[ray] = Player.y + rayDirY * distance;
        }

        float angleDiff = (current_angle - Player.angle) * 0.01745329251f;
        distances[ray] = distance * cosf(angleDiff);
    }
}


void projection() {
    int centroY = 400;
    float width = 5.88f;

    for (int ray2 = 0; ray2 < max_rays; ray2++) {
        int height = 25000 / distances[ray2];

        int maphitX = wallMapX[ray2];
        int maphitY = wallMapY[ray2];

        int mapValue = map[maphitY][maphitX];

        if (mapValue > 0) {
            float offset;

            if (hitVertical[ray2]) {
                offset = fmodf(hitY[ray2], 16.0f);
            } else {
                offset = fmodf(hitX[ray2], 16.0f);
            }

            float texCoord = offset / 16.0f;
            int texX = texCoord * wallTextures[mapValue].width;

            Rectangle source = {
                (float)texX, 0,
                1, (float)wallTextures[mapValue].height
            };

            Rectangle dest = {
                ray2 * width, centroY - height / 2,
                width + 1, height
            };
            
            
            float darkness = 1.0f - (distances[ray2] / 100.0f);
            darkness = fmaxf(0.1f, darkness);
            
            Color tint = {
                255 * darkness,  // R
                255 * darkness,  // G
                255 * darkness,  // B
                255
            };
            
            DrawTexturePro(wallTextures[mapValue], source, dest, (Vector2){0, 0}, 0.0f, tint);
        }
    }
}