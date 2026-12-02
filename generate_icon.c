#include "raylib.h"
#include <stdlib.h>
#include <math.h>

int main()
{
    float angle = PI;
    float offset = 2.0f * PI / 3.0f;
    Rectangle playerRect = {160, 384, 256, 48};
    Vector2 ballCenter = {192, 128};
    float ballRadius = 20.0f;
    Color playerColor = RED;
    Color ballColor = SKYBLUE;

    InitWindow(512, 512, "Icon");

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(BLACK);

        for (int i = 15; i >= 0; i--)
        {
            float k = (1.0f - ((float)i + 1.0f) / 16.0f) / 2.0f;

            DrawRectangleGradientEx((Rectangle){playerRect.x - 8 * i, playerRect.y, playerRect.width, playerRect.height},
                                    (Color){255, 255, 255, (unsigned char)(128 * k)},
                                    (Color){playerColor.r, playerColor.g, playerColor.b, (unsigned char)(k * (64 + 64 * sinf(angle * 2)))},
                                    (Color){playerColor.r, playerColor.g, playerColor.b, (unsigned char)(k * (64 + 64 * sinf(angle * 2 + offset)))},
                                    (Color){playerColor.r, playerColor.g, playerColor.b, (unsigned char)(k * (64 + 64 * sinf(angle * 2 + offset * 2.0f)))});
        }

        DrawRectangleGradientEx(playerRect,
                                (Color){255, 255, 255, 128},
                                (Color){playerColor.r, playerColor.g, playerColor.b, (unsigned char)(96 + 96 * sinf(angle))},
                                (Color){playerColor.r, playerColor.g, playerColor.b, (unsigned char)(96 + 96 * sinf(angle + offset))},
                                (Color){playerColor.r, playerColor.g, playerColor.b, (unsigned char)(96 + 96 * sinf(angle + offset * 2.0f))});
        DrawRectangleLinesEx(playerRect, 1, (Color){playerColor.r, playerColor.g, playerColor.b, 128});

        for (int i = 15; i >= 0; i--)
        {
            float k = (1.0f - ((float)i + 1.0f) / 16.0f) / 2.0f;

            DrawCircleGradient((Vector2){ballCenter.x + 4 * i, ballCenter.y + 8 * i}, ballRadius,
                               (Color){255, 255, 255, (unsigned char)(k * (128 + 64 * sinf(angle * 2)))},
                               (Color){ballColor.r, ballColor.g, ballColor.b, (unsigned char)(k * (128 + 64 * cosf(angle * 2)))});
        }

        DrawCircleGradient(ballCenter, ballRadius,
                           (Color){255, 255, 255, (unsigned char)(208 + 32 * sinf(angle))},
                           (Color){ballColor.r, ballColor.g, ballColor.b, (unsigned char)(208 + 32 * cosf(angle))});
        DrawCircleLinesV(ballCenter, ballRadius,
                         (Color){ballColor.r, ballColor.g, ballColor.b, 192});

        EndDrawing();
    }

    TakeScreenshot("icons/icon.png");
    CloseWindow();

    return 0;
}