
#include <stdio.h>
#include <stdlib.h>

#include "playlist.h"
#include "song.h"
int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Usage: %s <playlist file>\n", argv[0]);
        return 1;
    }

    int count = 0;
    Song *playlist = load_playlist(argv[1], &count);

    if (playlist == NULL) {
        return 1;
    }

    printf("=== Full View ===\n\n");
    print_each(playlist, count, print_song);

    printf("=== Short View ===\n\n");
    print_each(playlist, count, print_song_short);

    free(playlist);

    return 0;
}
