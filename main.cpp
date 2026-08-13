#include <iostream>
#include <raylib.h>
#include <vector>
#include <string>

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

Pin pin;
std::vector<Ball> balls;

int main() {

    // Game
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
    float time_ball_falls_change = 0.25f;


    InitWindow(screen_width, screen_height, "Bowl!");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        /*
        CALCULATE
        */

        float deltaTime = GetFrameTime();


        // Ball appereance
        time_count += deltaTime;
        if (time_count > time_ball_falls) {
            Ball b{(float)GetRandomValue(20, screen_width-70), 0, 50, 50, BLUE, DARKBLUE};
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
            balls[i].y += 500 * deltaTime;

            // Check Collision
            if (CheckCollisionRecs(pinHitbox, balls[i].GetHitBox())) {
                hearts -= 1;
                balls.erase(balls.begin()+i);

                if (hearts == 0) {
                    points = 0;
                    time_ball_falls = 1.5f;
                    hearts = 3;
                    balls.clear();

                    break;
                }

            }

            // Erase Ball
            if (balls[i].y > screen_height) {
                points += 1;

                // Ball Appareance Time
                if (points % 5 == 0 && time_ball_falls >= 0.5f) {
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
        DrawText("Points", screen_width/2-25, 30, 15, WHITE);
        DrawText(std::to_string(points).c_str(), screen_width/2-25, 50, 100, WHITE);
        // Heart
        for (int i = 0; i < hearts; i++) {
            DrawRectangle(10, 10, 25, 25, RED);
            DrawRectangle(40, 10, 25, 25, RED);
            DrawRectangle(25, 20, 25, 25, RED);
        }

        EndDrawing();

    }

    CloseWindow();



    return 0;
}