#include "raylib.h"

Vector2 ShearPoint(Vector2 point, Vector2 pivot, float shx, float shy)
{
    // Translate to pivot
    float x = point.x - pivot.x;
    float y = point.y - pivot.y;

    // Apply shear
    float xNew = x + shx * y;
    float yNew = y + shy * x;

    // Translate back
    return { xNew + pivot.x, yNew + pivot.y };
}

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "2D Shearing - raylib (C++)");

    // Original rectangle
    Vector2 rect[4] =
    {
        { 300, 250 },
        { 450, 250 },
        { 450, 350 },
        { 300, 350 }
    };

    // Pivot point (center)
    Vector2 pivot = { 375, 300 };

    float shx = 0.0f;
    float shy = 0.0f;

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // Controls
        if (IsKeyDown(KEY_A)) shx -= 0.01f;
        if (IsKeyDown(KEY_D)) shx += 0.01f;
        if (IsKeyDown(KEY_W)) shy -= 0.01f;
        if (IsKeyDown(KEY_S)) shy += 0.01f;

        if (IsKeyPressed(KEY_R))
        {
            shx = 0.0f;
            shy = 0.0f;
        }

        // Apply shearing
        Vector2 sheared[4];
        for (int i = 0; i < 4; i++)
            sheared[i] = ShearPoint(rect[i], pivot, shx, shy);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("2D Shearing Demo", 10, 10, 20, DARKGRAY);
        DrawText("A/D = X-Shear  |  W/S = Y-Shear  |  R = Reset", 10, 40, 18, GRAY);

        // Draw pivot
        DrawCircleV(pivot, 5, RED);

        // Draw sheared rectangle
        for (int i = 0; i < 4; i++)
            DrawLineV(sheared[i], sheared[(i + 1) % 4], BLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
