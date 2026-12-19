#include <raylib.h>
#include <vector>

const int screenwidth = 800;
const int screenheight = 800;

struct fish {
    Texture2D texture;
    float x, y, speed;
};

typedef struct {
    std::vector<Texture2D> frames;
    float time = 0.0f;
    float frame_speed = 0.40f;
    int currentframe = 0;

    void update() {
        time += GetFrameTime();
        if (time >= frame_speed) {
            time = 0.0f;
            currentframe++;
            if (currentframe >= frames.size()) {
                currentframe = 0;
            }
        }
    }

    void draw(float x, float y, float scale) {
        DrawTextureEx(frames[currentframe], Vector2{x, y}, 0.0f, scale, WHITE);
    }
} Anim;

int main() {
    InitWindow(screenwidth, screenheight, "Cat Game");
    SetTargetFPS(60);

    int score = 0, misses = 0;
    float scale = 0.25f;

    Anim idle;
    Anim walkleft;
    Anim walkright;

    idle.frames = {
        LoadTexture("cat_sprites/01_idle/idle_1.png"),
        LoadTexture("cat_sprites/01_idle/idle_2.png"),
        LoadTexture("cat_sprites/01_idle/idle_3.png"),
        LoadTexture("cat_sprites/01_idle/idle_4.png")
    };
    walkleft.frames = {
        LoadTexture("cat_sprites/02_move_left/move_left_1.png"),
        LoadTexture("cat_sprites/02_move_left/move_left_2.png"),
        LoadTexture("cat_sprites/02_move_left/move_left_3.png"),
        LoadTexture("cat_sprites/02_move_left/move_left_4.png"),
        LoadTexture("cat_sprites/02_move_left/move_left_5.png")
    };
    walkright.frames = {
        LoadTexture("cat_sprites/03_move_right/move_right_1.png"),
        LoadTexture("cat_sprites/03_move_right/move_right_2.png"),
        LoadTexture("cat_sprites/03_move_right/move_right_3.png"),
        LoadTexture("cat_sprites/03_move_right/move_right_4.png"),
        LoadTexture("cat_sprites/03_move_right/move_right_5.png")
    };

    std::vector<Texture2D> items = {
        LoadTexture("cat_sprites/07_items/fish_blue.png"),
        LoadTexture("cat_sprites/07_items/fish_gold.png"),
        LoadTexture("cat_sprites/07_items/fish_silver.png")
    };

    std::vector<fish> fishs;
    float spawntimer = 0.0f;
    float spawninterval = 1.0f;

    idle.frame_speed = 1.0f;

    // Raised floor (20px old margin + 30px raise)
    float floorY = screenheight - 50;
    float catx = screenwidth / 2 - (idle.frames[0].width * scale) / 2;
    float caty = floorY - (idle.frames[0].height * scale);

    while (!WindowShouldClose()) {
        // 1. UPDATE
        spawntimer += GetFrameTime();
        if (spawntimer >= spawninterval) {
            spawntimer = 0.0f;
            fish newfish;
            newfish.texture = items[GetRandomValue(0, items.size() - 1)];
            newfish.x = GetRandomValue(0, screenwidth - newfish.texture.width * scale);
            newfish.y = -newfish.texture.height * scale;
            newfish.speed = GetRandomValue(100, 300);
            fishs.push_back(newfish);
        }

        // Move cat and clamp to screen edges
        if (IsKeyDown(KEY_LEFT)) {
            catx -= 7;
            walkleft.update();
            if (catx < 0) {
                catx = 0;
            }
        } else if (IsKeyDown(KEY_RIGHT)) {
            catx += 7;
            walkright.update();
            if (catx + walkright.frames[0].width * scale > screenwidth) {
                catx = screenwidth - walkright.frames[0].width * scale;
            }
        } else {
            idle.update();
        }

        // Update fish, check catch, or vanish at floorY
        Rectangle catRec = { catx, caty, idle.frames[0].width * scale, idle.frames[0].height * scale };
        for (int i = fishs.size() - 1; i >= 0; i--) {
            fishs[i].y += fishs[i].speed * GetFrameTime();

            Rectangle fishRec = { fishs[i].x, fishs[i].y, fishs[i].texture.width * scale, fishs[i].texture.height * scale };

            if (CheckCollisionRecs(catRec, fishRec)) {
                fishs.erase(fishs.begin() + i);
                score++;
            } else if (fishs[i].y + fishs[i].texture.height * scale > floorY) {
                fishs.erase(fishs.begin() + i);
                misses++;
            }
        }

        // 2. DRAW
        BeginDrawing();
        ClearBackground(Color{35, 35, 38, 255});

        DrawLine(0, floorY, screenwidth, floorY, Color{60, 60, 65, 255});
        DrawText(TextFormat("Score: %i", score), 10, 10, 20, WHITE);
        DrawText(TextFormat("Misses: %i", misses), 10, 40, 20, WHITE);

        for (fish f : fishs) {
            DrawTextureEx(f.texture, Vector2{f.x, f.y}, 0.0f, scale, WHITE);
        }

        if (IsKeyDown(KEY_LEFT)) {
            walkleft.draw(catx, caty, scale);
        } else if (IsKeyDown(KEY_RIGHT)) {
            walkright.draw(catx, caty, scale);
        } else {
            idle.draw(catx, caty, scale);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}