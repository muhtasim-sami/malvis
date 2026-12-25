CC      = gcc
CFLAGS  = -Wall -Wextra -O2 -Iinclude $(shell pkg-config --cflags gl glu glut 2>/dev/null)
LDFLAGS = $(shell pkg-config --libs gl glu glut 2>/dev/null) -lm

SRC = $(wildcard src/*.c)
OBJ = $(SRC:.c=.o)

malvis: $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: tests/test_collision tests/test_event tests/test_animation
	./tests/test_collision
	./tests/test_event
	./tests/test_animation

tests/test_%: tests/test_%.c $(filter-out src/main.c,$(wildcard src/*.c))
	$(CC) $(CFLAGS) -Iinclude $^ -o $@ -lm

clean:
	rm -f $(OBJ) malvis tests/test_collision tests/test_event tests/test_animation

.PHONY: clean test
