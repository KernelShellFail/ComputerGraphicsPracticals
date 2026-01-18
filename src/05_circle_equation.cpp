#include "raylib.h"
#include <cmath>
#include <vector>

struct Point {
    int x, y;
};

// Draw a circle using the circle equation
void DrawCircleEquation(int xc, int yc, int r, Color color)
{
    for (int x = -r; x <= r; x++)
    {
        int y = (int)round(sqrt(r * r - x * x));

        // Draw all 8 symmetric points
        DrawPixel(xc + x, yc + y, color);
        DrawPixel(xc + x, yc - y, color);
        DrawPixel(xc - x, yc + y, color);
        DrawPixel(xc - x, yc - y, color);
    }
}

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Interactive Circle Drawing");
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

            DrawCircleEquation(points[0].x, points[0].y, radius, BLUE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
