#include <raylib.h>
#include <string>
#include <iostream>

int main() {


    InitWindow(800, 800, "First Game");

    SetTargetFPS(60);

    int circleRadius = 20;
    double circleY = 400;
    double circleVelocity = 0;

    double gravity = -9.8;



    while (!WindowShouldClose()) {
        // 1. Event Handling
        float deltaTime = GetFrameTime();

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
                std::cout << "ok";
            }
        }





        //3.  Drawing
        BeginDrawing();
        ClearBackground(BLACK);
        DrawCircle(400, circleY, circleRadius, WHITE);
        std::string energy_txt = "Velocity: " + std::to_string(circleVelocity);
        DrawText(energy_txt.c_str(),20, 10, 50, WHITE);


        EndDrawing();
    }

    CloseWindow();

    return 0;
}