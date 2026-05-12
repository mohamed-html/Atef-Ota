#include "levels.h"
#include "raylib.h"
#include <vector>
#include <cmath>

extern bool levelComplete;

struct Projectile {
    Vector2 pos;
    Vector2 speed;
    bool active;
    bool isPlayer;
};

class Level4 : public Level {
private:
    Texture2D bg;
    Texture2D playerCatTex;
    Texture2D playerHumanTex;
    Texture2D bossTex;
    
    Rectangle player;
    float velocityY = 0.0f;
    const float gravity = 0.5f;
    const float jumpForce = -12.0f;
    const float speed = 5.0f;
    bool isGrounded = false;
    
    Rectangle boss;
    int playerHP = 3;
    int bossHP = 10;
    
    std::vector<Projectile> projectiles;
    float bossTimer = 0.0f;
    float shootCooldown = 0.0f;
    
    bool bossDefeated = false;
    bool gameOver = false;
    float endTimer = 0.0f;

public:
    void Load() override {
        bg = LoadTexture("lvl4_bg.png"); // Use new background

        Image imgCat = LoadImage("atef.png");
        ImageColorReplace(&imgCat, WHITE, BLANK);
        playerCatTex = LoadTextureFromImage(imgCat);
        UnloadImage(imgCat);

        playerHumanTex = LoadTexture("human_atef.png");

        // Load Pharaoh boss and remove white bg
        Image imgBoss = LoadImage("pharaoh.png");
        ImageColorReplace(&imgBoss, WHITE, BLANK);
        bossTex = LoadTextureFromImage(imgBoss);
        UnloadImage(imgBoss);

        // ... rest of your Load() code
        
        player = { 50, 400, 60, 60 };
        boss = { 600, 300, 120, 150 };
        
        playerHP = 3;
        bossHP = 15;
        projectiles.clear();
        bossDefeated = false;
        gameOver = false;
        ::levelComplete = false;
        velocityY = 0;
    }

    void Unload() override {
        UnloadTexture(bg);
        UnloadTexture(playerCatTex);
        UnloadTexture(playerHumanTex);
        UnloadTexture(bossTex);
    }

    void Update(float dt) override {
        if (::levelComplete) return;

        if (gameOver) {
            if (IsKeyPressed(KEY_R)) Load();
            return;
        }

        if (bossDefeated) {
            endTimer += dt;
            if (endTimer > 3.0f) {
                ::levelComplete = true;
            }
            return;
        }

        // Player Movement
        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) player.x += speed;
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) player.x -= speed;
        
        if (player.x < 0) player.x = 0;
        if (player.x > 800 - player.width) player.x = 800 - player.width;

        velocityY += gravity;
        player.y += velocityY;

        if (player.y >= 500) {
            player.y = 500;
            velocityY = 0.0f;
            isGrounded = true;
        } else {
            isGrounded = false;
        }

        if (isGrounded && (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W))) {
            velocityY = jumpForce;
            isGrounded = false;
        }

        // Player Shooting
        shootCooldown -= dt;
        if (IsKeyPressed(KEY_SPACE) && shootCooldown <= 0) {
            projectiles.push_back({{player.x + player.width, player.y + 20}, {10.0f, 0}, true, true});
            shootCooldown = 0.4f;
        }

        // Boss Logic
        bossTimer += dt;
        boss.y = 250 + sin(bossTimer * 2.5f) * 120.0f; // Boss floats up and down
        
        if (fmod(bossTimer, 1.2f) < dt) {
            // Straight shot
            projectiles.push_back({{boss.x, boss.y + boss.height/2}, {-8.0f, 0}, true, false});
            
            // Aimed shot
            float dx = player.x - boss.x;
            float dy = player.y - boss.y;
            float mag = sqrt(dx*dx + dy*dy);
            projectiles.push_back({{boss.x, boss.y + boss.height/2}, {(dx/mag)*6.0f, (dy/mag)*6.0f}, true, false});
        }

        // Projectiles Update
        for (auto& p : projectiles) {
            if (!p.active) continue;
            p.pos.x += p.speed.x;
            p.pos.y += p.speed.y;

            Rectangle pRec = { p.pos.x, p.pos.y, 15, 15 };
            
            if (p.isPlayer) {
                if (CheckCollisionRecs(pRec, boss)) {
                    bossHP--;
                    p.active = false;
                    if (bossHP <= 0) {
                        bossDefeated = true;
                        player.y -= 60; // Adjust position for taller human sprite
                        player.height = 120; // Assume human sprite is taller
                    }
                }
            } else {
                if (CheckCollisionRecs(pRec, player)) {
                    playerHP--;
                    p.active = false;
                    if (playerHP <= 0) gameOver = true;
                }
            }
            
            if (p.pos.x < 0 || p.pos.x > 800 || p.pos.y < 0 || p.pos.y > 600) {
                p.active = false;
            }
        }
    }

    void Draw() override {
        ClearBackground(BLACK);
        
        DrawTexturePro(bg, {0, 0, (float)bg.width, (float)bg.height}, {0, 0, 800, 600}, {0,0}, 0, Fade(WHITE, 0.7f));
        DrawRectangle(0, 560, 800, 40, DARKBROWN);

        for (const auto& p : projectiles) {
            if (p.active) {
                DrawCircle(p.pos.x, p.pos.y, 8, p.isPlayer ? SKYBLUE : PURPLE);
            }
        }

        if (!bossDefeated) {
            // Simply draw the Pharaoh texture, no red box behind it!
            DrawTexturePro(bossTex, { 0,0,(float)bossTex.width, (float)bossTex.height }, boss, { 0,0 }, 0, WHITE);
            DrawText(TextFormat("Boss HP: %d", bossHP), 600, 50, 20, RED);
            DrawTexturePro(playerCatTex, { 0,0,(float)playerCatTex.width, (float)playerCatTex.height }, player, { 0,0 }, 0, WHITE);
        }
        else {
            DrawTexturePro(playerHumanTex, {0,0,(float)playerHumanTex.width, (float)playerHumanTex.height}, player, {0,0}, 0, WHITE);
            DrawText("THE CURSE IS BROKEN!", 220, 200, 30, GOLD);
        }

        DrawText(TextFormat("HP: %d", playerHP), 20, 20, 24, GREEN);
        DrawText("A/D: Move | W: Jump | SPACE: Shoot", 10, 570, 16, WHITE);

        if (gameOver) {
            DrawRectangle(0,0,800,600, Fade(BLACK, 0.8f));
            DrawText("YOU PERISHED...", 280, 250, 30, RED);
            DrawText("Press R to Retry", 310, 300, 20, WHITE);
        }
        if (::levelComplete) {
            DrawRectangle(0,0,800,600, Fade(BLACK, 0.8f));
            DrawText("ALF MABROOK! ATEF is not OTA!", 120, 250, 30, GREEN);
            DrawText("Press ENTER to return to Menu", 220, 310, 20, WHITE);
        }
    }
};

Level* CreateLevel4() { return new Level4(); }
