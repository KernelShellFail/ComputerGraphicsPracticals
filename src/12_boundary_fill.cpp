#include "raylib.h"
#include <vector>

struct Point
{
    int x;
    int y;
};

bool ColorEquals(const Color& a, const Color& b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

/* 8-connected Boundary Fill */
#include <cstring>   // memcpy

void BoundaryFill8(Image& image, int startX, int startY, Color fill, Color boundary)
{
    if (startX < 0 || startY < 0 ||
        startX >= image.width || startY >= image.height)
        return;

    Color* pixels = LoadImageColors(image);

    auto index = [&](int x, int y)
    {
        return y * image.width + x;
    };

    Color startColor = pixels[index(startX, startY)];
    if (ColorEquals(startColor, boundary) || ColorEquals(startColor, fill))
    {
        UnloadImageColors(pixels);
        return;
    }

    std::vector<Point> stack;
    stack.reserve(image.width * image.height);
    stack.push_back({ startX, startY });

    while (!stack.empty())
    {
        Point p = stack.back();
        stack.pop_back();

        int x = p.x;
        int y = p.y;

        if (x < 0 || y < 0 || x >= image.width || y >= image.height)
            continue;

        Color& current = pixels[index(x, y)];

        if (!ColorEquals(current, boundary) && !ColorEquals(current, fill))
        {
            current = fill;

            // 8-connected neighbors
            stack.push_back({ x + 1, y });
            stack.push_back({ x - 1, y });
            stack.push_back({ x, y + 1 });
            stack.push_back({ x, y - 1 });

            stack.push_back({ x + 1, y + 1 });
            stack.push_back({ x - 1, y - 1 });
            stack.push_back({ x + 1, y - 1 });
            stack.push_back({ x - 1, y + 1 });
        }
    }

    // 🔴 COPY BACK TO IMAGE
    size_t dataSize = GetPixelDataSize(image.width, image.height, image.format);
    memcpy(image.data, pixels, dataSize);

    UnloadImageColors(pixels);
}


int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "8-Connected Boundary Fill - raylib (C++)");

    Image image = GenImageColor(screenWidth, screenHeight, RAYWHITE);

    // Draw boundary
    ImageDrawRectangleLines(&image, (Rectangle){200, 150, 400, 300}, 1, BLACK);

    Texture2D texture = LoadTextureFromImage(image);

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Vector2 mouse = GetMousePosition();
            BoundaryFill8(image, (int)mouse.x, (int)mouse.y, RED, BLACK);
            UpdateTexture(texture, image.data);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTexture(texture, 0, 0, WHITE);
        DrawText("Click inside boundary to fill (8-connected)", 10, 10, 20, DARKGRAY);
        EndDrawing();
    }

    UnloadTexture(texture);
    UnloadImage(image);
    CloseWindow();

    return 0;
}
