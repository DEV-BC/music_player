CC     = gcc
CFLAGS = -Wall -Wextra -g
RAYINC = -I/usr/local/include
RAYLIB = -L/usr/local/lib -lraylib -lm -lpthread -ldl -lX11

music_player: main.o song.o playlist.o
	$(CC) $(CFLAGS) -o music_player main.o song.o playlist.o

main.o: main.c song.h playlist.h
	$(CC) $(CFLAGS) -c main.c

song.o: song.c song.h
	$(CC) $(CFLAGS) -c song.c

playlist.o: playlist.c playlist.h song.h
	$(CC) $(CFLAGS) -c playlist.c

test: test.c song.o playlist.o
	$(CC) $(CFLAGS) $(RAYINC) -o test test.c song.o playlist.o $(RAYLIB)

clean:
	rm -f *.o music_player test
