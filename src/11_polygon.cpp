#include "raylib.h"
#include <vector>
#include <cmath>

struct Point {
    int x, y;
};

// DDA Line Drawing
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

    InitWindow(screenWidth, screenHeight, "Interactive Polygon Drawing");
    SetTargetFPS(60);

    std::vector<Point> polygon; // store vertices
    bool polygonCompleted = false;

    while (!WindowShouldClose())
    {
        // ------------------
        // Input
        // ------------------
        if (!polygonCompleted && IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Point p = { GetMouseX(), GetMouseY() };
            polygon.push_back(p);
        }

        if (!polygonCompleted && IsKeyPressed(KEY_ENTER) && polygon.size() > 2)
        {
            polygonCompleted = true; // finish polygon
        }

        // ------------------
        // Drawing
        // ------------------
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Click to add polygon vertices", 10, 10, 20, DARKGRAY);
        DrawText("Press ENTER to close the polygon", 10, 40, 18, GRAY);

        // Draw vertices
        for (auto &p : polygon)
            DrawCircle(p.x, p.y, 5, RED);

        // Draw lines between vertices
        for (size_t i = 1; i < polygon.size(); i++)
        {
            DrawDDALine(polygon[i-1].x, polygon[i-1].y, polygon[i].x, polygon[i].y, BLUE);
        }

        // Close polygon if completed
        if (polygonCompleted && polygon.size() > 2)
        {
            DrawDDALine(polygon.back().x, polygon.back().y, polygon[0].x, polygon[0].y, BLUE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
