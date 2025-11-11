#include <iostream>
#include <string>
#include "raylib.h"
#include "cartesian.hpp"
#include "mandelbrot.hpp"
#include "constants.cpp"

int main()
{
    const auto stopwatchStart = std::chrono::high_resolution_clock::now();

    int scale = 190;
    float zoom = 1;
    int maxIterations = 100;
    auto offset = (Vector2){ 0, 0 };
    auto limits = (Vector2){ (float)SCREEN_WIDTH / scale, (float)SCREEN_HEIGHT / scale };
    Vector2 mouseCartesianPosition;
    std::vector<Vector2> stablePositions = Mandelbrot::GetStablePositions(SCREEN_WIDTH, SCREEN_HEIGHT, scale);

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Mandelbrot set");
    SetMouseCursor(MOUSE_CURSOR_CROSSHAIR);

    RenderTexture2D target = LoadRenderTexture(SCREEN_WIDTH, SCREEN_HEIGHT);
    Shader mandelbrotShader = LoadShader(nullptr, "../shaders/mandelbrot_set.fs");
    int maxIterationsLocation = GetShaderLocation(mandelbrotShader, "maxIterations");
    int offsetLocation = GetShaderLocation(mandelbrotShader, "offset");
    int limitsLocation = GetShaderLocation(mandelbrotShader, "limits");
    int zoomLocation = GetShaderLocation(mandelbrotShader, "zoom");

    SetShaderValue(mandelbrotShader, maxIterationsLocation, &maxIterations, SHADER_UNIFORM_INT);
    SetShaderValue(mandelbrotShader, offsetLocation, &offset, SHADER_UNIFORM_VEC2);
    SetShaderValue(mandelbrotShader, limitsLocation, &limits, SHADER_UNIFORM_VEC2);
    SetShaderValue(mandelbrotShader, zoomLocation, &zoom, SHADER_UNIFORM_FLOAT);

    const auto stopwatchEnd = std::chrono::high_resolution_clock::now();
    const auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(stopwatchEnd - stopwatchStart);
    printf("Started in: %lld milliseconds", milliseconds.count());

    while (!WindowShouldClose())
    {
        mouseCartesianPosition = Cartesian::GetPosition(GetMousePosition(), scale, zoom);

        if (IsMouseButtonUp(MOUSE_LEFT_BUTTON))
        {
            ShowCursor();
        }

        if (IsKeyDown(KEY_Z))
        {
            zoom *= 1.001;
            offset = mouseCartesianPosition;
            SetShaderValue(mandelbrotShader, zoomLocation, &zoom, SHADER_UNIFORM_FLOAT);
            SetShaderValue(mandelbrotShader, offsetLocation, &offset, SHADER_UNIFORM_VEC2);
        }

        if (IsKeyDown(KEY_X))
        {
            zoom /= 1.001;
            offset = mouseCartesianPosition;
            SetShaderValue(mandelbrotShader, zoomLocation, &zoom, SHADER_UNIFORM_FLOAT);
            SetShaderValue(mandelbrotShader, offsetLocation, &offset, SHADER_UNIFORM_VEC2);
        }

        BeginTextureMode(target);       // Enable drawing to texture
        ClearBackground(BLACK);     // Clear the render texture

        // Draw a rectangle in shader mode to be used as shader canvas
        // NOTE: Rectangle uses font white character texture coordinates,
        // so shader can not be applied here directly because input vertexTexCoord
        // do not represent full screen coordinates (space where want to apply shader)
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), BLACK);
        EndTextureMode();

        BeginDrawing();

            ClearBackground(BLACK);

            //Mandelbrot::DrawSetBoundaries(&stablePositions);
            BeginShaderMode(mandelbrotShader);
                DrawTextureEx(target.texture, (Vector2){ 0.0f, 0.0f }, 0.0f, 1.0f, WHITE);
            EndShaderMode();

            Cartesian::DrawPlane(scale, zoom);
            Cartesian::DrawCoordinates(mouseCartesianPosition, BLACK);

            if (IsMouseButtonDown(MOUSE_LEFT_BUTTON))
            {
                HideCursor();
                Mandelbrot::DrawIterations(Mandelbrot::GetIterations(mouseCartesianPosition), scale);
            }

        EndDrawing();
    }

    UnloadShader(mandelbrotShader);
    UnloadRenderTexture(target);
    CloseWindow();

    return 0;
}