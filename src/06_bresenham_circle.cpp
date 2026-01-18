#include "raylib.h"

// Draw circle using Bresenham's algorithm with specified center and radius
void DrawBresenhamCircle(int xc, int yc, int r, Color color)
{
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;

    while (x <= y)
    {
        // 8 symmetric points
        DrawPixel(xc + x, yc + y, color);
        DrawPixel(xc - x, yc + y, color);
        DrawPixel(xc + x, yc - y, color);
        DrawPixel(xc - x, yc - y, color);
        DrawPixel(xc + y, yc + x, color);
        DrawPixel(xc - y, yc + x, color);
        DrawPixel(xc + y, yc - x, color);
        DrawPixel(xc - y, yc - x, color);

        if (d < 0)
            d += 4 * x + 6;
        else
        {
            d += 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
}

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Bresenham Circle - Specified Origin");
    SetTargetFPS(60);

    // ------------------------
    // Specify circle parameters
    // ------------------------
    int centerX = 400;
    int centerY = 300;
    int radius = 150;

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Bresenham Circle with Specified Origin", 10, 10, 20, DARKGRAY);
        DrawText("Center: (400,300) | Radius: 150", 10, 40, 18, GRAY);

        // Draw circle
        DrawBresenhamCircle(centerX, centerY, radius, BLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
