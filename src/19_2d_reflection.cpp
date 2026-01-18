#include "raylib.h"

Vector2 ReflectX(Vector2 p) { return { p.x, -p.y }; }
Vector2 ReflectY(Vector2 p) { return { -p.x, p.y }; }
Vector2 ReflectOrigin(Vector2 p) { return { -p.x, -p.y }; }
Vector2 ReflectYEqualsX(Vector2 p) { return { p.y, p.x }; }

int main()
{
    const int screenWidth = 900;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "2D Reflection (Asymmetric Shape)");

    /*
        Asymmetric L-shaped polygon (left side)
    */
    Vector2 shape[6] =
    {
        { 150, 220 },
        { 260, 220 },
        { 260, 260 },
        { 200, 260 },
        { 200, 340 },
        { 150, 340 }
    };

    Vector2 reflected[6];

    int mode = 0;

    // Center points
    Vector2 leftCenter  = { 225, 300 };
    Vector2 rightCenter = { 675, 300 };

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // Input
        if (IsKeyPressed(KEY_ONE))   mode = 1;
        if (IsKeyPressed(KEY_TWO))   mode = 2;
        if (IsKeyPressed(KEY_THREE)) mode = 3;
        if (IsKeyPressed(KEY_FOUR))  mode = 4;
        if (IsKeyPressed(KEY_R))     mode = 0;

        // Apply reflection
        for (int i = 0; i < 6; i++)
        {
            Vector2 p = shape[i];

            // Move to origin
            p.x -= leftCenter.x;
            p.y -= leftCenter.y;

            if (mode == 1) p = ReflectX(p);
            if (mode == 2) p = ReflectY(p);
            if (mode == 3) p = ReflectOrigin(p);
            if (mode == 4) p = ReflectYEqualsX(p);

            // Move to right side
            p.x += rightCenter.x;
            p.y += rightCenter.y;

            reflected[i] = p;
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("2D Reflection (Asymmetric Shape)", 10, 10, 20, DARKGRAY);
        DrawText("1:X-axis  2:Y-axis  3:Origin  4:y=x  R:Reset", 10, 40, 18, GRAY);

        // Divider
        DrawLine(screenWidth / 2, 0, screenWidth / 2, screenHeight, LIGHTGRAY);

        DrawText("Original Shape", 150, 180, 18, DARKGRAY);
        DrawText("Reflected Shape", 610, 180, 18, DARKGRAY);

        // Draw original shape
        for (int i = 0; i < 6; i++)
            DrawLineV(shape[i], shape[(i + 1) % 6], BLUE);

        // Draw reflected shape
        for (int i = 0; i < 6; i++)
            DrawLineV(reflected[i], reflected[(i + 1) % 6], RED);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
