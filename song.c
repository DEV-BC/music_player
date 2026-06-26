#include "song.h"

#include <stdio.h>
#include <string.h>

void fill_song(Song *s, const char *title, const char *artist, int duration, float volume,
               PlayerState state) {
    strncpy(s->title, title, sizeof(s->title) - 1);
    s->title[sizeof(s->title) - 1] = '\0';
    strncpy(s->artist, artist, sizeof(s->artist) - 1);
    s->artist[sizeof(s->artist) - 1] = '\0';
    s->duration = duration;
    s->volume = volume;
    s->state = state;
}
void print_song(Song *s) {
    const char *state_str;

    if (s->state == PLAYING) {
        state_str = "Playing";
    } else if (s->state == PAUSED) {
        state_str = "Paused";
    } else {
        state_str = "Stopped";
    }
    printf("Title: %s\n", s->title);
    printf("Artist: %s\n", s->artist);
    printf("Duration: %d seconds\n", s->duration);
    printf("Volume: %.2f\n", s->volume);
    printf("State: %s\n", state_str);
    printf("---\n");
}

void print_song_short(Song *s) { printf("%-30s %s\n", s->title, s->artist); }

void print_each(Song *playlist, int count, SongPrinter fn) {
    for (int i = 0; i < count; i++) {
        fn(&playlist[i]);
    }
}
