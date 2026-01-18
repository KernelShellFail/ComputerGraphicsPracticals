#include "raylib.h"
#include <vector>
#include <cstring>

struct Point {
    int x;
    int y;
};

bool ColorEquals(const Color &a, const Color &b) {
    return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

void FloodFill8(Image &image, int startX, int startY, Color fillColor) {
    if (startX < 0 || startY < 0 ||
        startX >= image.width || startY >= image.height)
        return;

    Color *pixels = LoadImageColors(image);

    auto index = [&](int x, int y) {
        return y * image.width + x;
    };

    Color targetColor = pixels[index(startX, startY)];

    // No work needed
    if (ColorEquals(targetColor, fillColor)) {
        UnloadImageColors(pixels);
        return;
    }

    std::vector<Point> stack;
    stack.reserve(image.width * image.height);
    stack.push_back({startX, startY});

    while (!stack.empty()) {
        Point p = stack.back();
        stack.pop_back();

        int x = p.x;
        int y = p.y;

        if (x < 0 || y < 0 || x >= image.width || y >= image.height)
            continue;

        Color &current = pixels[index(x, y)];

        if (ColorEquals(current, targetColor)) {
            current = fillColor;

            // 8-connected neighbors
            stack.push_back({x + 1, y});
            stack.push_back({x - 1, y});
            stack.push_back({x, y + 1});
            stack.push_back({x, y - 1});

            stack.push_back({x + 1, y + 1});
            stack.push_back({x - 1, y - 1});
            stack.push_back({x + 1, y - 1});
            stack.push_back({x - 1, y + 1});
        }
    }

    // Copy modified pixels back to image
    size_t dataSize = GetPixelDataSize(image.width, image.height, image.format);
    memcpy(image.data, pixels, dataSize);

    UnloadImageColors(pixels);
}

int main() {
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "8-Connected Flood Fill - raylib (C++)");

    Image image = GenImageColor(screenWidth, screenHeight, RAYWHITE);

    // Draw some shapes to test flood fill
    ImageDrawRectangleLines(&image, (Rectangle){150, 120, 500, 350}, 1, BLACK);
    ImageDrawCircleLines(&image, 400, 300, 120, BLACK);
    ImageDrawRectangle(&image, 50, 50, 100, 100, GREEN);

    Texture2D texture = LoadTextureFromImage(image);

    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 mouse = GetMousePosition();
            FloodFill8(image, (int) mouse.x, (int) mouse.y, RED);
            UpdateTexture(texture, image.data);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawTexture(texture, 0, 0, WHITE);
        DrawText("Left Click = 8-connected Flood Fill", 10, 10, 20, DARKGRAY);
        EndDrawing();
    }

    UnloadTexture(texture);
    UnloadImage(image);
    CloseWindow();

    return 0;
}
