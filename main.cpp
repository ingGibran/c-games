#include <raylib.h>
#include <string>
#include <iostream>

int main() {


    InitWindow(800, 800, "First Game");

    SetTargetFPS(60);

    int circleRadius = 20;
    double circleY = 400;
    double circleVelocity = 0;

    double gravity = 0;



    while (!WindowShouldClose()) {
        // 1. Event Handling
        float deltaTime = GetFrameTime();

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
        DrawCircle(400, circleY, circleRadius, WHITE);
        if (circleVelocity != 0) {
            std::string energy_txt = "Velocity: " + std::to_string(circleVelocity);
            DrawText(energy_txt.c_str(),20, 30, 30, WHITE);
        }
        else if (circleVelocity == 0 && circleY == 400) {
            DrawText("Press SPACE",20, 10, 50, WHITE);
        }
        else {
            DrawText("END",20, 10, 50, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();

    return 0;
}