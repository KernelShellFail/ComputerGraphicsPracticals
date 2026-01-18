#include <iostream>
#include "raylib.h"
#include <cmath>

void MidpointEllipse(int xc, int yc, int rx, int ry) {
    float dx, dy, d1, d2;
    int x = 0, y = ry;

    d1 = (ry * ry) - (rx * rx * ry) + (0.25f * rx * rx);
    dx = 2 * ry * ry * x;
    dy = 2 * rx * rx * y;

    while (dx < dy) {
        DrawPixel(xc + x, yc + y, BROWN);
        DrawPixel(xc - x, yc + y, BROWN);
        DrawPixel(xc + x, yc - y, BROWN);
        DrawPixel(xc - x, yc - y, BROWN);

        x++;
        dx += 2 * ry * ry;
        if (d1 < 0)
            d1 += dx + ry * ry;
        else {
            y--;
            dy -= 2 * rx * rx;
            d1 += dx - dy + ry * ry;
        }
    }

    d2 = ((ry * ry) * ((x + 0.5f) * (x + 0.5f)))
       + ((rx * rx) * ((y - 1) * (y - 1)))
       - (rx * rx * ry * ry);

    while (y >= 0) {
        DrawPixel(xc + x, yc + y, BROWN);
        DrawPixel(xc - x, yc + y, BROWN);
        DrawPixel(xc + x, yc - y, BROWN);
        DrawPixel(xc - x, yc - y, BROWN);

        y--;
        dy -= 2 * rx * rx;
        if (d2 > 0)
            d2 += rx * rx - dy;
        else {
            x++;
            dx += 2 * ry * ry;
            d2 += dx - dy + rx * rx;
        }
    }
}

int main() {
    InitWindow(800, 450, "Midpoint Ellipse Algorithm");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(WHITE);

        MidpointEllipse(400, 225, 160, 90);

        EndDrawing();
    }
    CloseWindow();
    return 0;
}
