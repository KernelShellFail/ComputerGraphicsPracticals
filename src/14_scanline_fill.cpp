#include "raylib.h"
#include <vector>
#include <cstring>

bool ColorEquals(const Color& a, const Color& b)
{
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

struct Span
{
    int x;
    int y;
};

void ScanlineFloodFill(Image& image, int startX, int startY, Color fillColor)
{
    if (startX < 0 || startY < 0 ||
        startX >= image.width || startY >= image.height)
        return;

    Color* pixels = LoadImageColors(image);

    auto idx = [&](int x, int y)
    {
        return y * image.width + x;
    };

    Color targetColor = pixels[idx(startX, startY)];

    if (ColorEquals(targetColor, fillColor))
    {
        UnloadImageColors(pixels);
        return;
    }

    std::vector<Span> stack;
    stack.reserve(image.width * image.height);
    stack.push_back({ startX, startY });

    while (!stack.empty())
    {
        Span s = stack.back();
        stack.pop_back();

        int x = s.x;
        int y = s.y;

        // Move left
        int left = x;
        while (left >= 0 && ColorEquals(pixels[idx(left, y)], targetColor))
            left--;
        left++;

        // Move right
        int right = x;
        while (right < image.width && ColorEquals(pixels[idx(right, y)], targetColor))
            right++;
        right--;

        // Fill the scanline
        for (int i = left; i <= right; i++)
            pixels[idx(i, y)] = fillColor;

        // Check line above and below
        for (int i = left; i <= right; i++)
        {
            if (y > 0 && ColorEquals(pixels[idx(i, y - 1)], targetColor))
                stack.push_back({ i, y - 1 });

            if (y < image.height - 1 && ColorEquals(pixels[idx(i, y + 1)], targetColor))
                stack.push_back({ i, y + 1 });
        }
    }

    // Copy back to image
    size_t size = GetPixelDataSize(image.width, image.height, image.format);
    memcpy(image.data, pixels, size);

    UnloadImageColors(pixels);
}

int main()
{
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Scanline Flood Fill - raylib (C++)");

    Image image = GenImageColor(screenWidth, screenHeight, RAYWHITE);

    // Test shapes
    ImageDrawRectangleLines(&image, (Rectangle){150, 120, 500, 350}, 1, BLACK);
    ImageDrawCircleLines(&image, 400, 300, 120, BLACK);
    ImageDrawRectangle(&image, 50, 50, 100, 100, GREEN);

    Texture2D texture = LoadTextureFromImage(image);

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Vector2 mouse = GetMousePosition();
            ScanlineFloodFill(image, (int)mouse.x, (int)mouse.y, RED);
            UpdateTexture(texture, image.data);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTexture(texture, 0, 0, WHITE);
        DrawText("Left Click = Scanline Flood Fill (FAST)", 10, 10, 20, DARKGRAY);
        EndDrawing();
    }

    UnloadTexture(texture);
    UnloadImage(image);
    CloseWindow();

    return 0;
}
