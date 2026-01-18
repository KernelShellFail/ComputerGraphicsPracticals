#include "raylib.h"
#include <vector>
#include <cmath>

struct Point {
    int x, y;
};

// Draw circle using Bresenham's circle algorithm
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
        {
            d += 4 * x + 6;
        }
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

    InitWindow(screenWidth, screenHeight, "Interactive Bresenham Circle");
    SetTargetFPS(60);

    std::vector<Point> points; // store clicks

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

        DrawText("Click center then a point on circumference", 10, 10, 20, DARKGRAY);
        DrawText("Left Click = Add Point | ESC = Exit", 10, 40, 18, GRAY);

        // Draw clicked points
        for (auto &p : points)
            DrawCircle(p.x, p.y, 5, RED);

        // Draw circle if we have center + circumference point
        if (points.size() == 2)
        {
            int dx = points[1].x - points[0].x;
            int dy = points[1].y - points[0].y;
            int radius = (int)round(sqrt(dx * dx + dy * dy));

            DrawBresenhamCircle(points[0].x, points[0].y, radius, BLUE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
