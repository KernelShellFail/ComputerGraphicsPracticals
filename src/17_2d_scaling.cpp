#include "raylib.h"

Vector2 ScalePoint(Vector2 point, Vector2 pivot, float sx, float sy)
{
    // Translate to origin
    point.x -= pivot.x;
    point.y -= pivot.y;

    // Scale
    point.x *= sx;
    point.y *= sy;

    // Translate back
    point.x += pivot.x;
    point.y += pivot.y;

    return point;
}

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "2D Scaling - raylib (C++)");

    // Original rectangle vertices
    Vector2 rect[4] =
    {
        { 300, 250 },
        { 450, 250 },
        { 450, 350 },
        { 300, 350 }
    };

    // Pivot (center of rectangle)
    Vector2 pivot = { 375, 300 };

    float scale = 1.0f;

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // Scale control
        if (IsKeyDown(KEY_W)) scale += 0.01f;
        if (IsKeyDown(KEY_S)) scale -= 0.01f;

        // Limit scaling
        if (scale < 0.1f) scale = 0.1f;

        // Apply scaling
        Vector2 scaled[4];
        for (int i = 0; i < 4; i++)
            scaled[i] = ScalePoint(rect[i], pivot, scale, scale);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("2D Scaling Demo", 10, 10, 20, DARKGRAY);
        DrawText("W = Scale Up, S = Scale Down", 10, 40, 18, GRAY);

        // Draw pivot
        DrawCircleV(pivot, 5, RED);

        // Draw scaled rectangle
        for (int i = 0; i < 4; i++)
            DrawLineV(scaled[i], scaled[(i + 1) % 4], BLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
