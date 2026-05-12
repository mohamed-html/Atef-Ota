#include "levels.h"
#include <vector>

extern bool levelComplete;
extern Vector2 lastCheckpoint;

class Level3 : public Level {
private:
    Texture2D stationBg;
    Texture2D playerTex;
    Texture2D ticketTex;
    Texture2D gateTex;
    Camera2D camera;
    Rectangle player;
    float speed = 6.0f;
    std::vector<Rectangle> walls;
    Rectangle ticket;
    bool hasTicket = false;
    Rectangle exitGate;

public:
    void Load() override {
        // EXACT filename match for Visual Studio
        stationBg = LoadTexture("Luxor_station.png");

        Image imgAtef = LoadImage("atef.png");
        ImageColorReplace(&imgAtef, WHITE, BLANK);
        playerTex = LoadTextureFromImage(imgAtef);
        UnloadImage(imgAtef);

        Image imgTicket = LoadImage("ticket.png");
        ImageColorReplace(&imgTicket, WHITE, BLANK);
        ticketTex = LoadTextureFromImage(imgTicket);
        UnloadImage(imgTicket);

        Image imgGate = LoadImage("gate.png");
        ImageColorReplace(&imgGate, WHITE, BLANK);
        gateTex = LoadTextureFromImage(imgGate);
        UnloadImage(imgGate);

        // Bigger Cat (70x70)
        player = { 100, 100, 70, 70 };

        // Camera setup with zoom fixed
        camera = { { 400, 300 }, { player.x, player.y }, 0.0f, 1.0f };

        hasTicket = false;
        ::levelComplete = false;

        walls.clear();
        walls.push_back({ 0, 0, 1600, 20 });
        walls.push_back({ 0, 1180, 1600, 20 });
        walls.push_back({ 0, 0, 20, 1200 });
        walls.push_back({ 1580, 0, 20, 1200 });
        walls.push_back({ 300, 200, 40, 800 });
        walls.push_back({ 600, 0, 800, 40 });

        // Larger Ticket
        ticket = { 1450, 100, 55, 55 };
        // Taller Gate, positioned properly on the floor
        exitGate = { 730, 1000, 140, 180 };
    }

    void Unload() override {
        UnloadTexture(stationBg);
        UnloadTexture(playerTex);
        UnloadTexture(ticketTex);
        UnloadTexture(gateTex);
    }

    void Update(float dt) override {
        if (::levelComplete) return;

        float moveX = (IsKeyDown(KEY_D) - IsKeyDown(KEY_A)) * speed;
        player.x += moveX;
        for (const auto& wall : walls) {
            if (CheckCollisionRecs(player, wall)) player.x -= moveX;
        }

        float moveY = (IsKeyDown(KEY_S) - IsKeyDown(KEY_W)) * speed;
        player.y += moveY;
        for (const auto& wall : walls) {
            if (CheckCollisionRecs(player, wall)) player.y -= moveY;
        }

        if (!hasTicket && CheckCollisionRecs(player, ticket)) {
            hasTicket = true;
        }

        if (CheckCollisionRecs(player, exitGate) && hasTicket) {
            ::levelComplete = true;
            if (Level::maxUnlockedLevel < 4) {
                Level::maxUnlockedLevel = 4;
            }
        }

        camera.target = { player.x + 20, player.y + 20 };
    }

    void Draw() override {
        ClearBackground(BLACK);

        BeginMode2D(camera);

        // 1. Draw Background (with Error Detector)
        if (stationBg.id > 0) {
            DrawTexturePro(stationBg,
                { 0, 0, (float)stationBg.width, (float)stationBg.height },
                { 0, 0, 1600, 1200 }, { 0, 0 }, 0.0f, WHITE);
        }
        else {
            DrawText("ERROR: Luxor_station.png NOT FOUND!", (int)player.x - 150, (int)player.y - 60, 20, RED);
            DrawText("Put the image in the same folder as your .vcxproj file!", (int)player.x - 200, (int)player.y - 30, 16, YELLOW);
        }

        // 2. Draw Walls (Semi-transparent DARKGRAY)
        for (const auto& wall : walls) DrawRectangleRec(wall, Fade(DARKGRAY, 0.6f));

        // 3. Draw Ticket (with fallback)
        if (!hasTicket) {
            if (ticketTex.id > 0) {
                DrawTexturePro(ticketTex, { 0, 0, (float)ticketTex.width, (float)ticketTex.height }, ticket, { 0, 0 }, 0.0f, WHITE);
            }
            else {
                DrawRectangleRec(ticket, GOLD);
                DrawText("TICKET", (int)ticket.x - 10, (int)ticket.y - 20, 14, ORANGE);
            }
        }

        // 4. Draw Gate (with fallback)
        if (gateTex.id > 0) {
            DrawTexturePro(gateTex, { 0, 0, (float)gateTex.width, (float)gateTex.height }, exitGate, { 0, 0 }, 0.0f, hasTicket ? WHITE : Fade(WHITE, 0.5f));
        }
        else {
            DrawRectangleRec(exitGate, hasTicket ? GREEN : RED);
        }

        // 5. Draw Player (Cat)
        if (playerTex.id > 0) {
            DrawTexturePro(playerTex,
                { 0, 0, (float)playerTex.width, (float)playerTex.height },
                { player.x, player.y, player.width, player.height }, { 0, 0 }, 0.0f, WHITE);
        }
        else {
            DrawRectangleRec(player, ORANGE);
        }

        EndMode2D();

        DrawText("LUXOR STATION: Find your ticket!", 10, 10, 20, YELLOW);
        if (hasTicket) DrawText("TICKET READY - GO TO GATE", 10, 40, 20, GREEN);

        // --- NEW VICTORY SCREEN WITH BLACK FADE ---
        if (::levelComplete) {
            DrawRectangle(0, 0, 800, 600, Fade(BLACK, 0.85f));
            DrawText("ALF MABROOK! LEVEL COMPLETE!", 150, 250, 30, GREEN);
            DrawText("Press ENTER to face the Pharaoh!", 220, 310, 20, WHITE);
        }
    }
};

Level* CreateLevel3() {
    return new Level3();
}