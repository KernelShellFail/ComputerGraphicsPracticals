#include "raylib.h"
#include <vector>
#include <cmath>

struct Point {
    int x, y;
};

// Function to draw a line using Bresenham's algorithm
void DrawBresenhamLine(int x0, int y0, int x1, int y1, Color color)
{
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    int sx = x0 < x1 ? 1 : -1;
    int sy = y0 < y1 ? 1 : -1;

    int err = dx - dy;

    while (true)
    {
        DrawPixel(x0, y0, color);

        if (x0 == x1 && y0 == y1)
            break;

        int e2 = 2 * err;

        if (e2 > -dy)
        {
            err -= dy;
            x0 += sx;
        }

        if (e2 < dx)
        {
            err += dx;
            y0 += sy;
        }
    }
}

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Interactive Bresenham Line Drawing");
    SetTargetFPS(60);

    std::vector<Point> points; // store clicked points

    while (!WindowShouldClose())
    {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Point p = { GetMouseX(), GetMouseY() };
            points.push_back(p);

            // Keep only last 2 points
            if (points.size() > 2) points.erase(points.begin());
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Click two points to draw Bresenham line", 10, 10, 20, DARKGRAY);
        DrawText("Left Click = Add Point | ESC = Exit", 10, 40, 18, GRAY);

        // Draw clicked points
        for (auto &p : points)
            DrawCircle(p.x, p.y, 5, RED);

        // Draw line if we have 2 points
        if (points.size() == 2)
            DrawBresenhamLine(points[0].x, points[0].y, points[1].x, points[1].y, BLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
