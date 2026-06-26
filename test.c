#include "raylib.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"

int main(void) {
    InitWindow(800, 600, "Music Player");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(GetColor(0x1a1a2eff));

        DrawText("Music Player", 320, 40, 28, RAYWHITE);
        DrawText("Now Playing:", 40, 120, 16, GRAY);
        DrawText("Bohemian Rhapsody - Queen", 40, 145, 20, RAYWHITE);
        float progress = 0.45f;
        GuiSlider((Rectangle){40, 300, 720, 12}, NULL, NULL, &progress, 0.0f, 1.0f);

        if (GuiButton((Rectangle){340, 360, 120, 40}, "PLAY")) {
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
