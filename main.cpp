#include <raylib.h>
#include <string>
#include <iostream>

int main() {


    InitWindow(800, 800, "First Game");

    SetTargetFPS(60);

    int circleRadius = 20;
    double circleY = 400;
    double circleX = 400;
    double circleVelocity = 0;

    double gravity = 0;



    while (!WindowShouldClose()) {
        // 1. Event Handling
        float deltaTime = GetFrameTime();

        if (gravity == 0) {
            if (IsKeyDown(KEY_W)) {
                circleY -= 5;
            } else if (IsKeyDown(KEY_A)) {
                circleX -= 5;
            } else if (IsKeyDown(KEY_S)) {
                circleY += 5;
            } else if (IsKeyDown(KEY_D)) {
                circleX += 5;
            }
        }

        if (IsKeyPressed(KEY_SPACE)) {
            gravity = -9.8;
        }


        // 2.  Updating Positions

        // Movimiento
        if (circleY < 780 || circleVelocity != 0) {
            circleY -= circleVelocity;
            circleVelocity += gravity * deltaTime;
        }

        // Rebote
        if (circleY >= 780) {

            circleY = 780;
            circleVelocity = -0.6 * circleVelocity;

            if (std::abs(circleVelocity) < 0.5) {
                circleVelocity = 0;
            }
        }

        //3.  Drawing
        BeginDrawing();
        ClearBackground(BLACK);

        DrawCircle(circleX, circleY, circleRadius, WHITE);

        std::string x_text = "X: " +std::to_string(int(800-circleX));
        DrawText(x_text.c_str(), circleX + 50, circleY - 50, 30, WHITE);
        std::string y_text = "Y: " +std::to_string(int(800-circleY-20));
        DrawText(y_text.c_str(), circleX + 50, circleY - 10, 30, WHITE);

        if (circleVelocity != 0) {
            std::string energy_txt = "Velocity: " + std::to_string(circleVelocity) + " units/s";
            DrawText(energy_txt.c_str(),20, 30, 30, WHITE);
        }
        else if (gravity == 0) {
            std::string instructions = "Press SPACE\n  w\na  d   Move the ball\n  s";
            DrawText(instructions.c_str(),20, 10, 50, WHITE);
        }
        else {
            DrawText("END",20, 10, 50, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}