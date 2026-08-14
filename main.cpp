#include <iostream>
#include "raylib.h"


int main() {

    // Screen Settings
    const int screenWidth = 1000;
    const int screenHeight = 600;
    InitWindow(screenWidth, screenHeight, "Minecraft");

    // Camera Settings
    Camera3D camera = { 0 };
    camera.position = (Vector3){0.0f, 1.5f, 4.0f};
    camera.target = (Vector3){0.0f, 1.5f, 0.0f};
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    DisableCursor();

    SetTargetFPS(60);

    // Mapa
    const int mapSize = 8;
    int worldMap[mapSize][mapSize] = {
        {1, 1, 1, 1, 1, 1, 1, 1},
        {1, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 1, 1, 0, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 1},
        {1, 0, 1, 1, 0, 1, 0, 1},
        {1, 0, 0, 0, 0, 0, 0, 1},
        {1, 1, 1, 1, 1, 1, 1, 1},
        {1, 1, 1, 1, 1, 1, 1, 1}
    };

    /*
    GAME LOOP
    */
    while (!WindowShouldClose()) {

        UpdateCamera(&camera, CAMERA_FIRST_PERSON);

        BeginDrawing();
            ClearBackground(SKYBLUE);

            BeginMode3D(camera);

                DrawPlane((Vector3){0.0f, 0.0f, 0.0f}, (Vector2){32.0f, 32.0f}, LIGHTGRAY);
                for (int x = 0; x < mapSize; x++) {
                    for (int z = 0; z < mapSize; z++) {
                        if (worldMap[x][z] == 1) {
                            // Centrar el mapa alrededor del punto (0,0)
                            float posX = (float)x - (mapSize / 2.0f);
                            float posZ = (float)z - (mapSize / 2.0f);
                            float posY = 0.5f; // Elevamos el cubo para que repose sobre el suelo (Y=0)

                            Vector3 blockPosition = { posX, posY, posZ };

                            // Dibujar el bloque sólido (color tierra/madera)
                            DrawCube(blockPosition, 1.0f, 1.0f, 1.0f, DARKBROWN);
                            // Dibujar las líneas del borde del bloque (negro)
                            DrawCubeWires(blockPosition, 1.0f, 1.0f, 1.0f, BLACK);
                        }
                    }
                }

            EndMode3D();

            DrawRectangle(10, 10, 220, 70, Fade(SKYBLUE, 0.5f));
            DrawRectangle(10, 10, 220, 70, BLUE);
            DrawText("Controles Minecraft:", 20, 20, 10, BLACK);
            DrawText("- Mover: W/A/S/D", 20, 40, 10, DARKGRAY);
            DrawText("- Mirar: Ratón", 20, 60, 10, DARKGRAY);

            DrawFPS(screenWidth - 100, 10);

            DrawText("Presiona ESC para salir", screenWidth - 200, 30, 10, DARKGRAY);

        EndDrawing();

    }
    CloseWindow();
    return 0;
}
