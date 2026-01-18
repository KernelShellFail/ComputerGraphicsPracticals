#include "raylib.h"

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Rainbow");
    SetTargetFPS(60);

    // Rainbow colors (classic ROYGBIV)
    Color rainbow[] = { RED, ORANGE, YELLOW, GREEN, BLUE, VIOLET, PINK };

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(SKYBLUE); // sky color

        DrawText("Rainbow 🌈", 20, 20, 20, DARKGRAY);

        int rainbowWidth = 20;      // thickness of each band
        int radius = 250;            // starting radius of outermost arc
        int centerX = screenWidth/2;
        int centerY = screenHeight;  // bottom of the rainbow

        // Draw rainbow arcs from outermost to innermost
        for (int i = 0; i < 7; i++)
        {
            for (int w = 0; w < rainbowWidth; w++) // make it thick
            {
                DrawCircleLines(centerX, centerY, radius - w, rainbow[i]);
            }
            radius -= rainbowWidth; // next inner band
        }

        // Optional: add clouds
        DrawCircle(centerX - 200, centerY, 50, WHITE);
        DrawCircle(centerX - 150, centerY + 10, 60, WHITE);
        DrawCircle(centerX + 200, centerY, 50, WHITE);
        DrawCircle(centerX + 150, centerY + 10, 60, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
