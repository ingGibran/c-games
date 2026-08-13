#include <iostream>
#include <raylib.h>
#include <vector>
#include <string>
#include <map>

class Pin {
public:
    float x, y;
    int width, height;
    Color primary_color;
    Color secundary_color;

    Rectangle GetHitBox() {
        return {x, y, (float)width, (float)height};
    }

    void Draw() {
        // Base
        DrawRectangle((int)x, (int)y, width, height, primary_color);
        // Head
        DrawRectangle((int)x+width/4, (int)y-width+5, width/2, height/2, primary_color);
        // Desing
        DrawRectangle((int)x+width/4, (int)y-width+18, width/2, height/4, secundary_color);
    }

};

class Ball {
public:
    float x, y;
    int width, height;
    Color primary_color;
    Color secundary_color;

    Rectangle GetHitBox() {
        return {x, y, (float)width, (float)height};
    }

    void Draw() {
        // Base
        DrawRectangle(x, y, width, height, primary_color);
        // Design
        DrawRectangle(x+width/4, y+height/8, width/4, height/4, secundary_color);
        DrawRectangle(x+width-20, y+height/8, width/4, height/4, secundary_color);
        DrawRectangle(x+20, y+height/2, width/4, height/4, secundary_color);
    }
};

void DrawHeart(float heart_x, float heart_y) {
    DrawRectangle(heart_x+5, heart_y-5, 20, 5, RED);
    DrawRectangle(heart_x+45, heart_y-5, 20, 5, RED);

    DrawRectangle(heart_x, heart_y, 30, 10, RED);

    DrawRectangle(heart_x+40, heart_y, 30, 10, RED);
    DrawRectangle(heart_x, heart_y+5, 70, 15, RED);
    DrawRectangle(heart_x+5, heart_y+20, 60, 10, RED);
    DrawRectangle(heart_x+13, heart_y+30, 45, 10, RED);
    DrawRectangle(heart_x+20, heart_y+40, 30, 5, RED);
    DrawRectangle(heart_x+25, heart_y+45, 20, 5, RED);

}

class ButtonMenu {
public:
    float x, y;
    float width, height;
    std::string text;
    Color foreground;
    Color background;

    Rectangle GetHitbox() {
        return {x, y, width, height};
    }

    void Draw() {
        DrawRectangle(x, y, width, height, background);
        DrawText(text.c_str(), x+width/8+10, y+height/8+5, 40, foreground);
    }
};

// Game States
enum States {
    MENU,
    START,
    GAME,
    DEATH
};

void DrawDeathMenu(int screen_width, int screen_height, States& states) {
    std::map<std::string, float> game_settings;
    ButtonMenu play_again_btn{150, 275, 300, 80, "Play Again", WHITE, GREEN};
    ButtonMenu exit_btn{200, 475,  200, 80, "Menu", WHITE, GRAY};

    // Clicks
    Vector2 mousePoint = GetMousePosition();

    bool play_again_btn_hovered = CheckCollisionPointRec(mousePoint, play_again_btn.GetHitbox());
    bool exit_btn_hovered = CheckCollisionPointRec(mousePoint, exit_btn.GetHitbox());

    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT)) {
        if (play_again_btn_hovered) {
            states = START;
            std::cout << "CONTINUE" << std::endl;
        }
        if (exit_btn_hovered) {
            std::cout << "END" << std::endl;
            CloseWindow();
        }
    }

    // Draw
    play_again_btn.Draw();
    exit_btn.Draw();

}



Pin pin;
std::vector<Ball> balls;

int main() {

    // Game
    States game_state = GAME;
    const int screen_width = 600;
    const int screen_height = 800;
    int points = 0;
    int hearts = 3;

    // Pin
    float pin_velocity = 400.0f;
    pin.x = screen_width / 2;
    pin.y = screen_height / 2 + screen_height / 4;
    pin.width = 30;
    pin.height = 50;
    pin.primary_color = WHITE;
    pin.secundary_color = RED;

    // Ball
    float time_count = 0.0f;
    float time_ball_falls = 1.5f;
    float time_ball_falls_change = 0.2f;
    float ball_movement = 500.0f;


    InitWindow(screen_width, screen_height, "Bowl!");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        /*
        CALCULATE
        */

        // States
        if (game_state == MENU) {
            points = 0.0f;
            time_ball_falls = 0.0f;
            ball_movement = 0.0f;
            pin_velocity = 0.0f;
            hearts = 0.0f;
            balls.clear();
        }
        else if (game_state == START) {
            points = 0.0f;
            time_ball_falls = 1.5f;
            ball_movement = 500.0f;
            pin_velocity = 400.0f;
            hearts = 3.0f;
            balls.clear();
            game_state = GAME;
        }
        else if (game_state == DEATH) {
            time_ball_falls = 100.0f;
            ball_movement = 0.0f;
            pin_velocity = 0.0f;
            balls.clear();
        } else {

        }

        // No Hearts
        if (hearts == 0) {
            time_ball_falls = 100.0f;
            ball_movement = 0.0f;
            pin_velocity = 0.0f;
            balls.clear();
        }

        float deltaTime = GetFrameTime();


        // Ball appereance
        time_count += deltaTime;
        if (time_count > time_ball_falls) {
            Ball b{(float)GetRandomValue(5, screen_width-55), 0, 50, 50, BLUE, DARKBLUE};
            balls.push_back(b);
            time_count = 0;
        }


        /*
        UPDATE
        */

        // Player Hitbox
        Rectangle pinHitbox = pin.GetHitBox();


        for (int i = balls.size()-1; i >= 0; i--) {
            // Ball Movement
            balls[i].y += ball_movement * deltaTime;

            // Check Collision
            if (CheckCollisionRecs(pinHitbox, balls[i].GetHitBox())) {
                hearts -= 1;
                balls.erase(balls.begin()+i);
                if (hearts == 0) {
                    game_state = States::DEATH;
                }

            }

            // Erase Ball
            if (balls[i].y > screen_height) {
                points += 1;

                // Ball Appareance Time
                if (points % 5 == 0 && time_ball_falls >= 0.3f) {
                    time_ball_falls -= time_ball_falls_change;
                }

                balls.erase(balls.begin()+i);

            }
        }


        // Movement
        if (IsKeyDown(KEY_W) && pin.y-pin.height > screen_height/2) {
            pin.y -= pin_velocity * deltaTime;
        }
        if (IsKeyDown(KEY_A) && pin.x > 0) {
            pin.x -= pin_velocity * deltaTime;
        }
        if (IsKeyDown(KEY_D) && pin.x < screen_width-pin.width) {
            pin.x += pin_velocity * deltaTime;
        }
        if (IsKeyDown(KEY_S) && pin.y+pin.height < screen_height) {
            pin.y += pin_velocity * deltaTime;
        }

        /*
        DRAWING
        */

        BeginDrawing();
        ClearBackground(BLACK);
        // Background
        DrawRectangle(0, 0, screen_width, screen_height, BROWN);
        DrawRectangle(0, screen_height/2, screen_width, 20, RED);
        // Pin
        pin.Draw();
        // Balls
        for (auto& b : balls) {
            b.Draw();
        }
        // Points
        DrawText("Points", screen_width-150, 10, 15, WHITE);
        DrawText(std::to_string(points).c_str(), screen_width-150, 30, 100, WHITE);
        // Heart
        for (int i = 0; i < hearts; i++) {
            DrawHeart(80*i, 10);
        }
        // Death Menu
        if (game_state == DEATH) {
            DrawDeathMenu(screen_width, screen_height, game_state);
        }
        EndDrawing();

    }

    CloseWindow();

    return 0;
}