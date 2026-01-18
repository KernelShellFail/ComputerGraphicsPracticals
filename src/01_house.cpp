#include "raylib.h"

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "raylib - smaller image");

    Texture2D texture = LoadTexture("../imgs/home.png");

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        int w = GetScreenWidth();
        int h = GetScreenHeight();

        // Fit scale
        float scaleX = (float)w / texture.width;
        float scaleY = (float)h / texture.height;
        float fitScale = (scaleX < scaleY) ? scaleX : scaleY;

        // Make it smaller (tweak this!)
        float marginScale = 0.8f;   // 80% of the fitted size
        float scale = fitScale * marginScale;

        // Center it
        float drawWidth = texture.width * scale;
        float drawHeight = texture.height * scale;

        float posX = (w - drawWidth) / 2.0f;
        float posY = (h - drawHeight) / 2.0f;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawTextureEx(
            texture,
            (Vector2){ posX, posY },
            0.0f,
            scale,
            WHITE
        );

        EndDrawing();
    }

    UnloadTexture(texture);
    CloseWindow();
    return 0;
}
