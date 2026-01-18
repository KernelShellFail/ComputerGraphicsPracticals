#include "raylib.h"
#include <cmath>

Vector2 RotatePoint(Vector2 point, Vector2 pivot, float angle)
{
    float rad = angle * DEG2RAD;

    float s = sinf(rad);
    float c = cosf(rad);

    // Translate point to origin
    point.x -= pivot.x;
    point.y -= pivot.y;

    // Rotate
    float xnew = point.x * c - point.y * s;
    float ynew = point.x * s + point.y * c;

    // Translate back
    point.x = xnew + pivot.x;
    point.y = ynew + pivot.y;

    return point;
}

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "2D Rotation - raylib (C++)");

    // Rectangle vertices
    Vector2 rect[4] =
    {
        { 300, 250 },
        { 450, 250 },
        { 450, 350 },
        { 300, 350 }
    };

    // Pivot point (center of rectangle)
    Vector2 pivot = { 375, 300 };

    float angle = 0.0f;

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        if (IsKeyDown(KEY_A)) angle -= 1.0f;
        if (IsKeyDown(KEY_D)) angle += 1.0f;

        // Rotate all points
        Vector2 rotated[4];
        for (int i = 0; i < 4; i++)
            rotated[i] = RotatePoint(rect[i], pivot, angle);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("2D Rotation Demo", 10, 10, 20, DARKGRAY);
        DrawText("A = Rotate CCW, D = Rotate CW", 10, 40, 18, GRAY);

        // Draw pivot
        DrawCircleV(pivot, 5, RED);

        // Draw rotated rectangle
        for (int i = 0; i < 4; i++)
            DrawLineV(rotated[i], rotated[(i + 1) % 4], BLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
