#ifndef SONG_H
#define SONG_H

typedef enum {
    STOPPED,
    PLAYING,
    PAUSED,
} PlayerState;

typedef struct {
    char title[64];
    char artist[64];
    int duration;
    float volume;
    PlayerState state;
} Song;

typedef void (*SongPrinter)(Song *s);

void fill_song(Song *s, const char *title, const char *artist, int duration, float volume,
               PlayerState state);

void print_song(Song *s);
void print_song_short(Song *s);
void print_each(Song *playlist, int count, SongPrinter fn);

#endif // !SONG_H
