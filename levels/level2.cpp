#include "levels.h"
#include "raylib.h"
#include <algorithm>
#include <vector>
#include <cmath>

extern Vector2 lastCheckpoint;
extern bool levelComplete;

struct Towel {
    float x, y;
    float speed;
    bool active;
};

class Level2 : public Level {
private:
    Texture2D bg;
    Texture2D playerTex;
    Texture2D zizoTex;
    Texture2D sayesTex;
    Camera2D camera;

    Rectangle player;
    float velocityY = 0.0f;
    const float gravity = 0.5f;
    const float jumpForce = -12.0f;
    const float speed = 5.0f;
    bool isGrounded = false;

    Rectangle floor;
    Rectangle checkpoint;
    bool checkpointCollected = false;

    Rectangle zizoCart;
    bool hasEaten = false;

    Rectangle enemy;
    float throwTimer = 0.0f;
    const float throwInterval = 2.0f;

    std::vector<Towel> towels;
    const float towelSpeed = 300.0f;

    int playerHealth = 3;
    bool gameOverActive = false;

    const int screenWidth = 800;
    const int screenHeight = 600;

public:
    void Load() override {
        bg = LoadTexture("cairo_street.png");

        // Load your transparent images directly
        playerTex = LoadTexture("atef.png");
        zizoTex = LoadTexture("zizo1.png");
        sayesTex = LoadTexture("sayes1.png");

        player = { 100, 460, 50, 30 };
        if (lastCheckpoint.x == 0 && lastCheckpoint.y == 0) {
            lastCheckpoint = { 100, 460 };
        }

        camera.offset = { screenWidth / 2.0f, screenHeight / 2.0f };
        camera.rotation = 0.0f;
        camera.zoom = 1.0f;

        floor = { 0, 520, 2000, 80 };
        checkpoint = { 500, 480, 40, 40 };
        zizoCart = { 900, 340, 240, 180 };
        enemy = { 1300, 360, 90, 160 };

        playerHealth = 3;
        gameOverActive = false;
        checkpointCollected = false;
        towels.clear();
        throwTimer = 0.0f;
        velocityY = 0.0f;
        levelComplete = false;
    }

    void Unload() override {
        UnloadTexture(bg);
        UnloadTexture(playerTex);
        UnloadTexture(zizoTex);
        UnloadTexture(sayesTex);
    }

    void Update(float dt) override {
        if (levelComplete) return;

        if (gameOverActive) {
            if (IsKeyPressed(KEY_R)) {
                player = { lastCheckpoint.x, lastCheckpoint.y, 60, 60 };
                playerHealth = 3;
                gameOverActive = false;
                towels.clear();
                throwTimer = 0.0f;
                velocityY = 0.0f;
                if (lastCheckpoint.x < zizoCart.x) hasEaten = false;
            }
            return;
        }

        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) player.x += speed;
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) player.x -= speed;

        if (player.x < 0) player.x = 0;
        if (player.x > 2000 - player.width) player.x = 2000 - player.width;

        velocityY += gravity;
        player.y += velocityY;

        if (CheckCollisionRecs(player, floor)) {
            player.y = floor.y - player.height;
            velocityY = 0.0f;
            isGrounded = true;
        }
        else {
            isGrounded = false;
        }

        if (isGrounded && (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))) {
            velocityY = jumpForce;
            isGrounded = false;
        }

        if (!checkpointCollected && CheckCollisionRecs(player, checkpoint)) {
            checkpointCollected = true;
            lastCheckpoint = { player.x, player.y };
        }

        if (!hasEaten && CheckCollisionRecs(player, zizoCart)) {
            if (IsKeyPressed(KEY_E)) {
                playerHealth = 3;
                hasEaten = true;
            }
        }

        throwTimer += dt;
        if (throwTimer >= throwInterval) {
            throwTimer = 0.0f;
            if (std::abs(player.x - enemy.x) < 800) {
                // Anchor the towel 20 pixels above the floor so it sweeps the ground
                Towel newTowel = { enemy.x - 20, floor.y - 20, -towelSpeed, true };
                towels.push_back(newTowel);
            }
        }

        for (auto& t : towels) {
            if (t.active) {
                t.x += t.speed * dt;
                Rectangle tRect = { t.x, t.y, 25, 15 };
                if (CheckCollisionRecs(tRect, player)) {
                    t.active = false;
                    playerHealth--;
                    player.x += 30;
                    if (playerHealth <= 0) gameOverActive = true;
                }
            }
        }

        camera.target = { player.x + player.width / 2.0f, screenHeight / 2.0f };
        if (camera.target.x < screenWidth / 2.0f) camera.target.x = screenWidth / 2.0f;

        if (player.x > 1800) {
            levelComplete = true;
            Level::maxUnlockedLevel = 3;
        }
    }

    void Draw() override {
        ClearBackground(BLACK);

        DrawTexturePro(bg,
            { 0, 0, (float)bg.width, (float)bg.height },
            { 0, 0, 800, 600 },
            { 0, 0 }, 0.0f, WHITE);

        BeginMode2D(camera);

        if (!checkpointCollected) {
            DrawRectangleRec(checkpoint, YELLOW);
            DrawRectangleLinesEx(checkpoint, 2, GOLD);
        }

        // Draw Zizo Texture
        DrawTexturePro(zizoTex,
            { 0, 0, (float)zizoTex.width, (float)zizoTex.height },
            { zizoCart.x, zizoCart.y, zizoCart.width, zizoCart.height },
            { 0, 0 }, 0.0f, WHITE);

        if (!hasEaten && CheckCollisionRecs(player, zizoCart)) {
            DrawText("Press 'E' for Kebda", (int)zizoCart.x - 20, (int)zizoCart.y - 30, 16, GREEN);
        }

        // Draw Sayes Texture
        DrawTexturePro(sayesTex,
            { 0, 0, (float)sayesTex.width, (float)sayesTex.height },
            { enemy.x, enemy.y, enemy.width, enemy.height },
            { 0, 0 }, 0.0f, WHITE);

        for (const auto& t : towels) {
            if (t.active) DrawRectangle((int)t.x, (int)t.y, 25, 15, ORANGE);
        }

        DrawTexturePro(playerTex,
            { 0, 0, (float)playerTex.width, (float)playerTex.height },
            { player.x, player.y, player.width, player.height },
            { 0, 0 }, 0.0f, WHITE);

        EndMode2D();

        DrawText(TextFormat("HP: %d", playerHealth), 20, 20, 24, playerHealth > 1 ? GREEN : RED);
        DrawText("Move: A/D | Jump: W | Interact: E", 10, 560, 16, WHITE);

        if (gameOverActive) {
            DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.8f));
            DrawText("YA KHOSARA!", 260, 250, 40, RED);
            DrawText("Press R to Restart", 300, 310, 20, WHITE);
        }

        if (levelComplete && playerHealth > 0) {
            DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.8f));
            DrawText("ALF MABROOK!", 260, 250, 40, GREEN);
            DrawText("Press ENTER for next level", 270, 310, 20, WHITE);
        }
    }
};

Level* CreateLevel2() { return new Level2(); }