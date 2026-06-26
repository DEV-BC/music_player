#ifndef PLAYLIST_H
#define PLAYLIST_H

#include "song.h"

Song *load_playlist(const char *filename, int *count);
#endif // !PLAYLIST_H
