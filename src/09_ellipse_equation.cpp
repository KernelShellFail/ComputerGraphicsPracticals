#include <iostream>
#include "raylib.h"
#include <cmath>

void DrawEllipseEquation(int xc, int yc, int rx, int ry) {
    for (int x = -rx; x <= rx; x++) {
        float y = ry * sqrt(1.0f - (x * x) / (float)(rx * rx));
        DrawPixel(xc + x, yc + (int)y, PURPLE);
        DrawPixel(xc + x, yc - (int)y, PURPLE);
    }
}

int main() {
    InitWindow(800, 450, "Ellipse using Equation");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(WHITE);

        DrawEllipseEquation(400, 225, 150, 80);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
