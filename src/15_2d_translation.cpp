#include "raylib.h"

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "2D Translation - raylib (C++)");

    // Original object position
    Vector2 position = { 300, 200 };

    // Translation step
    float tx = 5.0f;
    float ty = 5.0f;

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {

        if (IsKeyDown(KEY_RIGHT)) position.x += tx;
        if (IsKeyDown(KEY_LEFT))  position.x -= tx;
        if (IsKeyDown(KEY_DOWN))  position.y += ty;
        if (IsKeyDown(KEY_UP))    position.y -= ty;


        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("2D Translation Demo", 10, 10, 20, DARKGRAY);
        DrawText("Use ARROW KEYS to translate the object", 10, 40, 18, GRAY);

        // Draw translated object
        DrawRectangleV(position, { 150, 100 }, BLUE);

        // Draw reference axes
        DrawLine(0, screenHeight / 2, screenWidth, screenHeight / 2, LIGHTGRAY);
        DrawLine(screenWidth / 2, 0, screenWidth / 2, screenHeight, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
