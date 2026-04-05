SRC=src/*.c
INCLUDE=include/*.h

CC=gcc
LFLAGS=-Wall -Wextra -g
LIB=-lSDL2 -lSDL2_ttf -lSDL2_image

EXE=floodit

all: $(SRC)
	$(CC) -o $(EXE) $(SRC) $(INCLUDE) $(LIB) $(LFLAGS)