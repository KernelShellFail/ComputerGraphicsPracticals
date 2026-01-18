#include "raylib.h"
#include <cmath>
#include <vector>

struct Point {
    int x, y;
};

// Generalized Bresenham algorithm
void DrawBresenhamLineGeneral(int x0, int y0, int x1, int y1, Color color)
{
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);

    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;

    bool steep = dy > dx;

    if (steep) // swap dx and dy
    {
        std::swap(dx, dy);
    }

    int err = 2 * dy - dx;

    for (int i = 0; i <= dx; i++)
    {
        DrawPixel(x0, y0, color);

        while (err >= 0)
        {
            if (steep)
                x0 += sx;
            else
                y0 += sy;
            err -= 2 * dx;
        }

        if (steep)
            y0 += sy;
        else
            x0 += sx;

        err += 2 * dy;
    }
}

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Generalized Bresenham Line Drawing");
    SetTargetFPS(60);

    std::vector<Point> points; // store clicked points

    while (!WindowShouldClose())
    {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Point p = { GetMouseX(), GetMouseY() };
            points.push_back(p);

            if (points.size() > 2) points.erase(points.begin());
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Click two points to draw generalized Bresenham line", 10, 10, 20, DARKGRAY);
        DrawText("Left Click = Add Point | ESC = Exit", 10, 40, 18, GRAY);

        // Draw points
        for (auto &p : points)
            DrawCircle(p.x, p.y, 5, RED);

        // Draw line if two points clicked
        if (points.size() == 2)
            DrawBresenhamLineGeneral(points[0].x, points[0].y, points[1].x, points[1].y, BLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
