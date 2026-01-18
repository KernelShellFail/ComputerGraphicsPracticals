#include "raylib.h"
#include <vector>
#include <cmath>

struct Point {
    int x, y;
};

// Draw ellipse using Midpoint Ellipse Algorithm
void DrawMidpointEllipse(int xc, int yc, int a, int b, Color color)
{
    int x = 0;
    int y = b;

    // Initial decision parameter for region 1
    double d1 = b * b - a * a * b + 0.25 * a * a;
    double dx = 2 * b * b * x;
    double dy = 2 * a * a * y;

    // Region 1
    while (dx < dy)
    {
        // 4-way symmetry
        DrawPixel(xc + x, yc + y, color);
        DrawPixel(xc - x, yc + y, color);
        DrawPixel(xc + x, yc - y, color);
        DrawPixel(xc - x, yc - y, color);

        if (d1 < 0)
        {
            x++;
            dx += 2 * b * b;
            d1 += dx + b * b;
        }
        else
        {
            x++;
            y--;
            dx += 2 * b * b;
            dy -= 2 * a * a;
            d1 += dx - dy + b * b;
        }
    }

    // Initial decision parameter for region 2
    double d2 = b * b * (x + 0.5) * (x + 0.5) + a * a * (y - 1) * (y - 1) - a * a * b * b;

    // Region 2
    while (y >= 0)
    {
        // 4-way symmetry
        DrawPixel(xc + x, yc + y, color);
        DrawPixel(xc - x, yc + y, color);
        DrawPixel(xc + x, yc - y, color);
        DrawPixel(xc - x, yc - y, color);

        if (d2 > 0)
        {
            y--;
            dy -= 2 * a * a;
            d2 += a * a - dy;
        }
        else
        {
            x++;
            y--;
            dx += 2 * b * b;
            dy -= 2 * a * a;
            d2 += dx - dy + a * a;
        }
    }
}

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Interactive Midpoint Ellipse Algorithm");
    SetTargetFPS(60);

    std::vector<Point> points; // store clicks

    while (!WindowShouldClose())
    {
        // Input
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Point p = { GetMouseX(), GetMouseY() };
            points.push_back(p);

            // Keep only last 2 points
            if (points.size() > 2) points.erase(points.begin());
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Click center then a point for horizontal & vertical radius", 10, 10, 20, DARKGRAY);
        DrawText("Left Click = Add Point | ESC = Exit", 10, 40, 18, GRAY);

        // Draw clicked points
        for (auto &p : points)
            DrawCircle(p.x, p.y, 5, RED);

        // Draw ellipse if 2 points clicked
        if (points.size() == 2)
        {
            int a = abs(points[1].x - points[0].x); // horizontal radius
            int b = abs(points[1].y - points[0].y); // vertical radius

            DrawMidpointEllipse(points[0].x, points[0].y, a, b, BLUE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
