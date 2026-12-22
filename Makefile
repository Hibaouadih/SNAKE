CC := cc
CFLAGS := -std=c11 -D_DEFAULT_SOURCE -O2 -Wall -Wextra -Isrc/include
SDL_CFLAGS := $(shell sdl2-config --cflags)
SDL_LIBS := $(shell sdl2-config --libs)
LDLIBS := $(SDL_LIBS) -lm
SOURCES := $(wildcard src/*.c)
TARGET := snake

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(wildcard src/include/*.h)
	$(CC) $(CFLAGS) $(SDL_CFLAGS) $(SOURCES) -o $@ $(LDLIBS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)
