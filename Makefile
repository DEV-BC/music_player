CC = gcc
CFLAGS = -Wall -Wextra -g 

music_player: main.o song.o playlist.o
	$(CC) $(CFLAGS) -o music_player main.o song.o playlist.o

main.o: main.c song.h 
	$(CC) $(CFLAGS) -c main.c 

song.o: song.c song.h
	$(CC) $(CFLAGS) -c song.c

playlist.o: playlist.c playlist.h  
	$(CC) $(CFLAGS) -c playlist.c 

clean:
	rm -f *.o music_player
