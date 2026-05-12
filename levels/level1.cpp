#include "levels.h"
#include "raylib.h"
#include <string>

extern Vector2 lastCheckpoint;
extern bool levelComplete;

enum ObjectType { SWITCH, AMULET, NOTE, DOOR };

struct Interactable {
    Rectangle bounds;
    ObjectType type;
    Color color;
    bool isActive;
};

class Level1 : public Level {
public:
    Texture2D bg;
    Texture2D playerTex;
    Rectangle player;

    float velocityY = 0.0f;
    bool isGrounded = false;
    const float gravity = 0.5f;
    const float jumpForce = -10.0f;
    const float speed = 5.0f;

    Rectangle floor;

    bool isLightOn = true;
    bool hasFoundAmulet = false;
    bool hasReadNote = false;
    bool taskExplore = false;

    std::string currentDialog = "";
    int dialogTimer = 0;

    Interactable lightSwitch;
    Interactable amulet;
    Interactable note;
    Interactable door;

    void Load() override {
        bg = LoadTexture("bg.png");

        // Remove white background from the cat sprite
        Image imgAtef = LoadImage("atef.png");
        ImageColorReplace(&imgAtef, WHITE, BLANK);
        playerTex = LoadTextureFromImage(imgAtef);
        UnloadImage(imgAtef);

        player = { 50, 500, 60, 60 };
        floor = { 0, 560, 800, 40 };

        lightSwitch = { { 700, 350, 30, 40 }, SWITCH, GRAY, true };
        amulet = { { 400, 480, 20, 20 }, AMULET, GOLD, true };

        // Change NOTE color from LIGHTGRAY to BLANK to make it invisible
        note = { { 50, 350, 25, 10 }, NOTE, BLANK, true };
        door = { { 700, 350, 60, 150 }, DOOR, BLANK, true };

        isLightOn = true;
        hasFoundAmulet = false;
        hasReadNote = false;
        taskExplore = false;
        levelComplete = false;
    }

    void Unload() override {
        UnloadTexture(bg);
        UnloadTexture(playerTex);
    }

    void Update(float dt) override {
        if (levelComplete) return;

        if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) player.x += speed;
        if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) player.x -= speed;

        if (player.x < 0) player.x = 0;
        if (player.x > 800 - player.width) player.x = 800 - player.width;
        if (player.x > 150) taskExplore = true;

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
        }

        if (IsKeyPressed(KEY_E) || IsKeyPressed(KEY_SPACE)) {
            Rectangle interactionZone = { player.x - 10, player.y - 10,
                                          player.width + 20, player.height + 20 };

            if (CheckCollisionRecs(interactionZone, lightSwitch.bounds)) {
                isLightOn = !isLightOn;
                currentDialog = "Okay... this is already weird enough.";
                dialogTimer = 180;
            }
            else if (amulet.isActive && CheckCollisionRecs(interactionZone, amulet.bounds)) {
                hasFoundAmulet = true;
                amulet.isActive = false;
                currentDialog = "This thing... it's still warm.\nYou did this to me, didn't you?";
                dialogTimer = 240;
            }
            else if (CheckCollisionRecs(interactionZone, note.bounds)) {
                hasReadNote = true;
                currentDialog = "The curse can only be undone in the southern temple.\nSeek the sanctum in Luxor...";
                dialogTimer = 300;
            }
            else if (CheckCollisionRecs(interactionZone, door.bounds)) {
                if (!hasReadNote) {
                    currentDialog = "I'm not leaving like this. I need to understand what happened.";
                    dialogTimer = 180;
                }
                else {
                    currentDialog = "I have a long journey ahead. Time to leave.";
                    dialogTimer = 180;
                    levelComplete = true;
                    Level::maxUnlockedLevel = 2;
                }
            }
        }

        if (dialogTimer > 0) dialogTimer--;

        if (player.x > 700) {
            levelComplete = true;
            Level::maxUnlockedLevel = 2;
        }
    }

    void Draw() override {
        ClearBackground(BLACK);

        Color bgTint = isLightOn ? WHITE : Fade(BLACK, 0.45f);
        DrawTexturePro(bg, { 0,0,(float)bg.width,(float)bg.height },
            { 0,0,800,600 }, { 0,0 }, 0.0f, bgTint);

        DrawRectangleRec(floor, Fade(BLACK, 0.5f));
        DrawRectangleRec(lightSwitch.bounds, GRAY);
        DrawRectangleRec(door.bounds, door.color);
        DrawRectangleRec(note.bounds, note.color);

        if (amulet.isActive) {
            Color glow = ((int)(GetTime() * 4) % 2 == 0) ? YELLOW : ORANGE;
            DrawRectangle(amulet.bounds.x - 2, amulet.bounds.y - 2,
                amulet.bounds.width + 4, amulet.bounds.height + 4, glow);
            DrawRectangleRec(amulet.bounds, amulet.color);
        }

        DrawTexturePro(playerTex, { 0,0,(float)playerTex.width,(float)playerTex.height },
            { player.x, player.y, player.width, player.height },
            { 0,0 }, 0.0f, WHITE);

        DrawRectangle(10, 10, 250, 130, Fade(BLACK, 0.7f));
        DrawText("TASKS:", 20, 20, 20, WHITE);
        DrawText(TextFormat("[%c] Explore the room", taskExplore ? 'X' : ' '), 20, 50, 10, taskExplore ? GREEN : WHITE);
        DrawText(TextFormat("[%c] Find the amulet", hasFoundAmulet ? 'X' : ' '), 20, 70, 10, hasFoundAmulet ? GREEN : WHITE);
        DrawText(TextFormat("[%c] Read the note", hasReadNote ? 'X' : ' '), 20, 90, 10, hasReadNote ? GREEN : WHITE);
        DrawText(TextFormat("[%c] Leave the apartment", levelComplete ? 'X' : ' '), 20, 110, 10, levelComplete ? GREEN : WHITE);

        if (dialogTimer > 0) {
            DrawRectangle(100, 100, 600, 80, Fade(BLACK, 0.8f));
            DrawRectangleLines(100, 100, 600, 80, WHITE);
            DrawText(currentDialog.c_str(), 120, 120, 20, WHITE);
        }

        if (levelComplete) {
            DrawRectangle(0, 0, 800, 600, Fade(BLACK, 0.85f));
            DrawText("Alf Mabrook!", 260, 250, 40, GREEN);
            DrawText("Press ENTER to continue to Cairo Street", 180, 320, 20, WHITE);
        }

        DrawText("Move: Arrows/A,D | Jump: Up/W | Interact: E/Space", 10, 580, 10, GRAY);
    }
};

Level* CreateLevel1() { return new Level1(); }
