CC      = gcc
CFLAGS  = -Wall -g

zipper: zipper.c zipper.h
	$(CC) $(CFLAGS) zipper.c -o zipper

clean:
	-rm zipper
