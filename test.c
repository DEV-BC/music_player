
#include <stdlib.h>

#include "playlist.h"
#include "raylib.h"
#include "song.h"

#define RAYGUI_IMPLEMENTATION
#include "raygui.h"
int main(void) {
    int count = 0;
    Song *playlist = load_playlist("songs.txt", &count);
    if (playlist == NULL) {
        return 1;
    }
    int selected = 0;
    float progress = 0.0f;
    PlayerState state = STOPPED;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(800, 600, "Music Player");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
            Vector2 mouse = GetMousePosition();
            for (int i = 0; i < count; i++) {
                Rectangle row = {40, 130 + i * 28, 720, 26};
                if (CheckCollisionPointRec(mouse, row)) {
                    selected = i;
                    progress = 0.0f;
                    state = STOPPED;
                }
            }
        }
        if (state == PLAYING) {
            progress += GetFrameTime() / playlist[selected].duration;
            if (progress >= 1.0f) {
                progress = 0.0f;
                if (selected < count - 1) {
                    selected++;
                } else {
                    state = STOPPED;
                }
            }
        }
        BeginDrawing();
        ClearBackground(GetColor(0x1a1a2eff));

        DrawText("Music Player", 320, 40, 28, RAYWHITE);
        DrawText("Now Playing:", 40, 72, 16, GRAY);
        const char *state_label =
            (state == PLAYING) ? "[PLAYING]" : (state == PAUSED) ? "[PAUSED]" : "[STOPPED]";
        DrawText(state_label, 600, 72, 14, GRAY);
        DrawText(playlist[selected].title, 150, 70, 18, RAYWHITE);
        DrawText(playlist[selected].artist, 150, 92, 14, GRAY);

        DrawText("playlist", 40, 115, 14, GRAY);
        for (int i = 0; i < count; i++) {
            Rectangle row = {40, 130 + i * 28, 720, 26};
            Color bg = (i == selected) ? GetColor(0x2a3a6eff) : GetColor(0x12122aff);
            Color text_col = (i == selected) ? RAYWHITE : GRAY;
            DrawRectangleRec(row, bg);
            DrawText(playlist[i].title, 52, 136 + i * 28, 16, text_col);
            DrawText(playlist[i].artist, 440, 136 + i * 28, 16, text_col);
        }
        int W = GetScreenWidth();
        int H = GetScreenHeight();
        GuiSlider((Rectangle){40, H * 0.7f, W - 80, 12}, NULL, NULL, &progress, 0.0f, 1.0f);

        if (GuiButton((Rectangle){260, 450, 80, 36}, "PREV")) {
            if (selected > 0) {
                selected--;
                progress = 0.0f;
                state = STOPPED;
            }
        }

        const char *play_label = (state == PLAYING) ? "PAUSE" : "PLAY";
        if (GuiButton((Rectangle){360, 450, 80, 36}, play_label)) {
            state = (state == PLAYING) ? PAUSED : PLAYING;
        }

        if (GuiButton((Rectangle){460, 450, 80, 36}, "NEXT")) {
            if (selected < count - 1) {
                selected++;
                progress = 0.0f;
                state = STOPPED;
            }
        }

        EndDrawing();
    }
    free(playlist);

    CloseWindow();
    return 0;
}
