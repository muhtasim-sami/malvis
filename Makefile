CC       = gcc
CFLAGS   = -Wall -Wextra -O2 -Iinclude
GL_CFLAGS = $(shell pkg-config --cflags gl glu glut 2>/dev/null)
GL_LIBS   = $(shell pkg-config --libs gl glu glut 2>/dev/null)
MATH_LIBS = -lm

# Headless core — no GL, no main. Tests link only these.
CORE_SRC = src/entity.c src/world.c src/collision.c src/event.c src/animation.c src/loader.c

# Full program — core + app/render/main.
APP_SRC  = $(CORE_SRC) src/app.c src/render.c src/main.c

# ---------- binary ----------
malvis: $(APP_SRC)
	$(CC) $(CFLAGS) $(GL_CFLAGS) $^ -o $@ $(GL_LIBS) $(MATH_LIBS)

# ---------- tests (headless) ----------
TEST_BIN = tests/test_collision tests/test_event tests/test_animation

test: $(TEST_BIN)
	@for t in $(TEST_BIN); do \
	    echo "== $$t =="; \
	    ./$$t || exit 1; \
	done

tests/test_%: tests/test_%.c $(CORE_SRC)
	$(CC) $(CFLAGS) $^ -o $@ $(MATH_LIBS)

# ---------- housekeeping ----------
clean:
	rm -f malvis $(TEST_BIN) src/*.o tests/*.o

.PHONY: clean test
