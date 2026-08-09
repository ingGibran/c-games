#include <raylib.h>
#include <string>
#include <iostream>

int main() {


    InitWindow(800, 800, "First Game");

    SetTargetFPS(60);

    int circleRadius = 20;
    int circleY = 400;
    double circleVelocity = 0;

    double gravity = -9.8;



    while (!WindowShouldClose()) {
        // 1. Event Handling
        float deltaTime = GetFrameTime();

        // 2.  Updating Positions

        // Rebote
        if (circleY < 820 && circleY > 780) {
            if (circleVelocity < 0.2 && circleVelocity > -0.2) {
                circleVelocity = 0;
                gravity = 0;
                circleY = 800-circleRadius;
                std::cout << "ok" << std::endl;
            }
            else {
                circleVelocity = -0.6*circleVelocity;
            }
        }



        // Movimiento
        circleY -= circleVelocity;
        circleVelocity += gravity * deltaTime;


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