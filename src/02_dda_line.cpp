#include "raylib.h"
#include <cmath>
#include <vector>

struct Point {
    int x, y;
};

// Function to draw a line using DDA algorithm
void DrawDDALine(int x0, int y0, int x1, int y1, Color color)
{
    int dx = x1 - x0;
    int dy = y1 - y0;

    int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);

    float Xinc = dx / (float)steps;
    float Yinc = dy / (float)steps;

    float x = x0;
    float y = y0;

    for (int i = 0; i <= steps; i++)
    {
        DrawPixel(round(x), round(y), color);
        x += Xinc;
        y += Yinc;
    }
}

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Interactive DDA Line Drawing");
    SetTargetFPS(60);

    std::vector<Point> points; // store clicked points

    while (!WindowShouldClose())
    {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Point p = { GetMouseX(), GetMouseY() };
            points.push_back(p);

            // Keep only last 2 points for drawing a line
            if (points.size() > 2) points.erase(points.begin());
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Click two points to draw DDA line", 10, 10, 20, DARKGRAY);
        DrawText("Left Click = Add Point | ESC = Exit", 10, 40, 18, GRAY);

        // Draw clicked points
        for (auto &p : points)
            DrawCircle(p.x, p.y, 5, RED);

        // Draw line if we have 2 points
        if (points.size() == 2)
            DrawDDALine(points[0].x, points[0].y, points[1].x, points[1].y, BLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
