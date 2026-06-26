

#include "playlist.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "song.h"
static PlayerState parse_state(const char *state) {
    if (strcmp(state, "PLAYING") == 0) {
        return PLAYING;
    }
    if (strcmp(state, "PAUSED") == 0) {
        return PAUSED;
    }

    return STOPPED;
}

Song *load_playlist(const char *filename, int *count) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        printf("Error: could not open %s\n", filename);
        return NULL;
    }

    int capacity = 4;

    Song *playlist = malloc(capacity * sizeof(Song));
    if (playlist == NULL) {
        fclose(f);
        return NULL;
    }

    char line[256];
    *count = 0;

    while (fgets(line, sizeof(line), f) != NULL) {
        line[strcspn(line, "\n")] = '\0';

        char title[64], artist[64], state_str[16];
        int duration;
        float volume;

        int parsed = sscanf(line, "%63[^,], %63[^,], %d, %f, %15s", title, artist, &duration,
                            &volume, state_str);

        if (parsed != 5) {
            continue;
        }

        if (*count == capacity) {
            capacity *= 2;
            Song *tmp = realloc(playlist, capacity * sizeof(Song));
            if (tmp == NULL) {
                free(playlist);
                fclose(f);
                return NULL;
            }
            playlist = tmp;
        }

        fill_song(&playlist[*count], title, artist, duration, volume, parse_state(state_str));
        (*count)++;
    }
    fclose(f);
    return playlist;
}
