CC=gcc

CFLAGS=-Wall -Wextra -O2

SRC=src/main.c src/args.c src/copy.c src/util.c

OUT=mydd

all:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

clean:
	rm -f $(OUT)
