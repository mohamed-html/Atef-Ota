#include "raylib.h"
#include "levels.h" // Updated include path based on your uploaded headers
#include <string>

// Global variables
Vector2 lastCheckpoint = { 0, 0 };
bool levelComplete = false;

enum GameScreen { LOADING, MENU, LEVEL_SELECT, GAMEPLAY };

// Forward declaration
Level* CreateLevel(int index);

int main() {
    const int virtualWidth = 800;
    const int virtualHeight = 600;

    InitWindow(1920, 1080, "Atef Ota");
    SetWindowState(FLAG_FULLSCREEN_MODE);
    SetTargetFPS(60);

    // Create a virtual canvas to draw on
    RenderTexture2D target = LoadRenderTexture(virtualWidth, virtualHeight);
    SetTextureFilter(target.texture, TEXTURE_FILTER_BILINEAR);

    GameScreen currentScreen = MENU;
    int selectedLevel = 1;
    Level* currentLevel = nullptr;

    Texture2D texMenu = LoadTexture("Menu.jpg");

    while (!WindowShouldClose()) {
        if (IsKeyPressed(KEY_F11)) ToggleFullscreen();

        // Scale mouse position back to virtual resolution
        Vector2 mp = GetMousePosition();
        mp.x = mp.x * virtualWidth / GetScreenWidth();
        mp.y = mp.y * virtualHeight / GetScreenHeight();

        switch (currentScreen) {
        case MENU:
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                if (CheckCollisionPointRec(mp, { 230, 380, 340, 90 }))
                    currentScreen = LEVEL_SELECT;
            }
            break;

        case LEVEL_SELECT:
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                Rectangle r1 = { 100, 150, 200, 120 };
                Rectangle r2 = { 350, 150, 200, 120 };
                Rectangle r3 = { 100, 300, 200, 120 };
                Rectangle r4 = { 350, 300, 200, 120 };

                if (CheckCollisionPointRec(mp, r1)) selectedLevel = 1;
                else if (Level::maxUnlockedLevel >= 2 && CheckCollisionPointRec(mp, r2)) selectedLevel = 2;
                else if (Level::maxUnlockedLevel >= 3 && CheckCollisionPointRec(mp, r3)) selectedLevel = 3;
                else if (Level::maxUnlockedLevel >= 4 && CheckCollisionPointRec(mp, r4)) selectedLevel = 4;
                else selectedLevel = 0;

                if (selectedLevel > 0) {
                    currentLevel = CreateLevel(selectedLevel);
                    if (currentLevel) {
                        currentLevel->Load();
                        levelComplete = false;
                        currentScreen = GAMEPLAY;
                    }
                }
                if (CheckCollisionPointRec(mp, { 10, 10, 100, 30 })) currentScreen = MENU;
            }
            break;

        case GAMEPLAY:
            if (currentLevel) {
                currentLevel->Update(GetFrameTime());

                if (levelComplete && IsKeyPressed(KEY_ENTER)) {
                    currentLevel->Unload();
                    delete currentLevel;

                    if (selectedLevel < 4) {
                        selectedLevel++;
                        currentLevel = CreateLevel(selectedLevel);
                        if (currentLevel) currentLevel->Load();
                        levelComplete = false;
                    }
                    else {
                        currentLevel = nullptr;
                        currentScreen = LEVEL_SELECT;
                    }
                }
            }
            break;
        }

        // --- 1. DRAW TO VIRTUAL CANVAS (800x600) ---
        BeginTextureMode(target);
        ClearBackground(BLACK);

        if (currentScreen == MENU) {
            // Draw menu stretched to virtual dimensions
            DrawTexturePro(texMenu,
                { 0, 0, (float)texMenu.width, (float)texMenu.height },
                { 0, 0, (float)virtualWidth, (float)virtualHeight },
                { 0, 0 }, 0.0f, WHITE);
        }
        else if (currentScreen == LEVEL_SELECT) {
            ClearBackground(DARKBLUE);
            DrawText("SELECT LEVEL", 250, 40, 40, WHITE);

            DrawRectangle(100, 150, 200, 120, BLUE);
            DrawRectangle(350, 150, 200, 120, (Level::maxUnlockedLevel >= 2) ? BLUE : GRAY);
            DrawRectangle(100, 300, 200, 120, (Level::maxUnlockedLevel >= 3) ? BLUE : GRAY);
            DrawRectangle(350, 300, 200, 120, (Level::maxUnlockedLevel >= 4) ? BLUE : GRAY);
            DrawText("Level 1", 150, 190, 20, WHITE);
            DrawText("Level 2", 400, 190, 20, (Level::maxUnlockedLevel >= 2) ? WHITE : DARKGRAY);
            DrawText("Level 3", 150, 340, 20, (Level::maxUnlockedLevel >= 3) ? WHITE : DARKGRAY);
            DrawText("Level 4", 400, 340, 20, (Level::maxUnlockedLevel >= 4) ? WHITE : DARKGRAY);
            DrawText(TextFormat("Max Unlocked: Level %d", Level::maxUnlockedLevel), 10, 550, 20, YELLOW);
        
        }
        else if (currentScreen == GAMEPLAY && currentLevel) {
            currentLevel->Draw(); // The 800x600 levels will draw perfectly here
        }

        EndTextureMode();

        // --- 2. DRAW VIRTUAL CANVAS TO ACTUAL SCREEN (1920x1080) ---
        BeginDrawing();
        ClearBackground(BLACK);

        // OpenGL render textures are flipped vertically, so source height must be negative
        DrawTexturePro(target.texture,
            { 0.0f, 0.0f, (float)target.texture.width, (float)-target.texture.height },
            { 0.0f, 0.0f, (float)GetScreenWidth(), (float)GetScreenHeight() },
            { 0, 0 }, 0.0f, WHITE);

        EndDrawing();
    }

    if (currentLevel) { currentLevel->Unload(); delete currentLevel; }
    UnloadTexture(texMenu);
    UnloadRenderTexture(target);
    CloseWindow();
    return 0;
}