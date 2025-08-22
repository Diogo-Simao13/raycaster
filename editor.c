#include "raylib.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Defina estas constantes para corresponder ao seu map.c
#define MAP_WIDTH 80
#define MAP_HEIGHT 80
#define TEXTURE_SIZE 64

// Inclua o arquivo map.c que contém a definição do mapa
#include "map.c"

#define TILE_SIZE 32
#define MAX_WALL_TYPES 14   
#define UI_HEIGHT 50
#define MAP_VIEW_WIDTH 1200
#define MAP_VIEW_HEIGHT 800

// Variáveis globais
int selectedWallType = 1;
Texture2D wallTextures[MAX_WALL_TYPES];
Camera2D camera = {0};
char statusMessage[128] = {0};
float statusMessageTime = 0;

void LoadTextures() {
    // Carrega texturas ou cria placeholders
    for (int i = 0; i < MAX_WALL_TYPES; i++) {
        char filename[32];
        sprintf(filename, "resources/wall%d.png", i+1);
        
        if (FileExists(filename)) {
            wallTextures[i] = LoadTexture(filename);
        } else {
            // Cria placeholder colorido
            Image img = GenImageColor(TEXTURE_SIZE, TEXTURE_SIZE, 
                (Color){GetRandomValue(50, 200), GetRandomValue(50, 200), 
                GetRandomValue(50, 200), 255});
            wallTextures[i] = LoadTextureFromImage(img);
            UnloadImage(img);
        }
    }
}

void SaveMapToFile() {
    FILE *file = fopen("map.c", "w");
    if (!file) {
        strcpy(statusMessage, "Erro ao abrir map.c para escrita!");
        statusMessageTime = 3.0f;
        return;
    }

    fprintf(file, "int map[%d][%d] = {\n", MAP_WIDTH, MAP_HEIGHT);
    
    for (int y = 0; y < MAP_HEIGHT; y++) {
        fprintf(file, "    {");
        for (int x = 0; x < MAP_WIDTH; x++) {
            fprintf(file, "%d", map[x][y]);
            if (x < MAP_WIDTH - 1) fprintf(file, ", ");
        }
        fprintf(file, "}%s\n", (y < MAP_HEIGHT - 1) ? "," : "");
    }
    
    fprintf(file, "};\n");
    fclose(file);
    
    strcpy(statusMessage, "Mapa salvo com sucesso em map.c!");
    statusMessageTime = 3.0f;
}

int main() {
    // Inicializa a janela
    InitWindow(MAP_VIEW_WIDTH, MAP_VIEW_HEIGHT + UI_HEIGHT, "Editor de Mapa Wolf3D-style");
    SetTargetFPS(60);
    
    // Configura a câmera
    camera.zoom = 1.0f;
    camera.offset = (Vector2){ MAP_VIEW_WIDTH/2.0f, MAP_VIEW_HEIGHT/2.0f };
    camera.target = (Vector2){ MAP_WIDTH*TILE_SIZE/2.0f, MAP_HEIGHT*TILE_SIZE/2.0f };
    
    LoadTextures();
    
    while (!WindowShouldClose()) {
        // Atualiza a câmera (pan com botão direito)
        if (IsMouseButtonDown(MOUSE_RIGHT_BUTTON)) {
            Vector2 delta = GetMouseDelta();
            delta.x *= -1.0f/camera.zoom;  // Substitui Vector2Scale
            delta.y *= -1.0f/camera.zoom;
            camera.target.x += delta.x;    // Substitui Vector2Add
            camera.target.y += delta.y;
        }
        
        // Zoom com roda do mouse
        float wheel = GetMouseWheelMove();
        if (wheel != 0) {
            camera.zoom += wheel * 0.1f;
            if (camera.zoom < 0.1f) camera.zoom = 0.1f;
            if (camera.zoom > 3.0f) camera.zoom = 3.0f;
        }
        
        // Edição do mapa com botão esquerdo
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            Vector2 mousePos = GetScreenToWorld2D(GetMousePosition(), camera);
            int mapX = (int)(mousePos.x / TILE_SIZE);
            int mapY = (int)(mousePos.y / TILE_SIZE);
            
            if (mapX >= 0 && mapX < MAP_WIDTH && mapY >= 0 && mapY < MAP_HEIGHT) {
                if (map[mapX][mapY] != selectedWallType) {
                    map[mapX][mapY] = selectedWallType;
                }
            }
        }
        
        // Substitua esta parte:
        // Teclas para selecionar tipo de parede
        for (int i = 0; i < MAX_WALL_TYPES; i++) {
            int key = (i < 9) ? KEY_ONE + i : 
                     (i == 9) ? KEY_ZERO :
                     (i == 10) ? KEY_MINUS :
                     (i == 11) ? KEY_EQUAL : KEY_BACKSPACE;
            
            if (IsKeyPressed(key)) {
                selectedWallType = (i == 12) ? 0 : (i + 1);
            }
        }

        // Por esta versão simplificada usando Z e X:
        if (IsKeyPressed(KEY_Z)) {  // Diminuir valor
            selectedWallType--;
            if (selectedWallType < 0) selectedWallType = MAX_WALL_TYPES;
        }
        if (IsKeyPressed(KEY_X)) {  // Aumentar valor
            selectedWallType++;
            if (selectedWallType > MAX_WALL_TYPES) selectedWallType = 0;
        }
        
        // Salvar com CTRL+S
        if (IsKeyDown(KEY_LEFT_CONTROL) && IsKeyPressed(KEY_S)) {
            SaveMapToFile();
        }
        
        // Atualiza tempo da mensagem de status
        if (statusMessageTime > 0) {
            statusMessageTime -= GetFrameTime();
        }
        
        // Desenha
        BeginDrawing();
        ClearBackground(RAYWHITE);
        
        BeginMode2D(camera);
        // Desenha o mapa
        for (int y = 0; y < MAP_HEIGHT; y++) {
            for (int x = 0; x < MAP_WIDTH; x++) {
                int tile = map[x][y];
                if (tile > 0 && tile <= MAX_WALL_TYPES) {
                    DrawTextureEx(wallTextures[tile-1], 
                                (Vector2){(float)x * TILE_SIZE, (float)y * TILE_SIZE}, 
                                0, 
                                (float)TILE_SIZE/TEXTURE_SIZE, 
                                WHITE);
                }
                // Grade
                DrawRectangleLines(x * TILE_SIZE, y * TILE_SIZE, TILE_SIZE, TILE_SIZE, 
                                 (Color){200, 200, 200, 100});
            }
        }
        EndMode2D();
        
        // UI
        DrawRectangle(0, MAP_VIEW_HEIGHT, MAP_VIEW_WIDTH, UI_HEIGHT, LIGHTGRAY);
        
        // Mostra tipo selecionado
        char typeText[32];
        sprintf(typeText, "Tipo: %d (%s)", selectedWallType, selectedWallType == 0 ? "Vazio" : "Parede");
        DrawText(typeText, 10, MAP_VIEW_HEIGHT + 10, 20, DARKGRAY);
        
        // Mini-preview da textura
        if (selectedWallType > 0) {
            DrawTextureEx(wallTextures[selectedWallType-1], 
                        (Vector2){150, MAP_VIEW_HEIGHT + 5}, 
                        0, 
                        0.5f, 
                        WHITE);
        }
        
        // Instruções
        DrawText("Botão Esquerdo: Colocar | Direito: Mover | Roda: Zoom | 1-0,-,=: Selecionar tipo | Backspace: Vazio | CTRL+S: Salvar", 
                300, MAP_VIEW_HEIGHT + 15, 15, DARKGRAY);
        
        // Mensagem de status
        if (statusMessageTime > 0) {
            DrawText(statusMessage, MAP_VIEW_WIDTH/2 - MeasureText(statusMessage, 20)/2, 
                    MAP_VIEW_HEIGHT + 10, 20, (statusMessage[0] == 'E') ? RED : DARKGREEN);
        }
        
        EndDrawing();
    }
    
    // Libera texturas
    for (int i = 0; i < MAX_WALL_TYPES; i++) {
        UnloadTexture(wallTextures[i]);
    }
    
    CloseWindow();
    return 0;
}