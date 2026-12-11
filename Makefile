CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=c17 -Isrc
PKG_CONFIG ?= pkg-config

RAYLIB_CFLAGS := $(shell $(PKG_CONFIG) --cflags raylib 2>/dev/null)
RAYLIB_LIBS := $(shell $(PKG_CONFIG) --libs raylib 2>/dev/null)

TARGET := gomoku
SRC := $(wildcard src/*.c)
OBJ := $(SRC:src/%.c=build/%.o)
DEP := $(OBJ:.o=.d)

.PHONY: all term gui run clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(RAYLIB_LIBS)

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) $(RAYLIB_CFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p build

-include $(DEP)

term: $(TARGET)
	./$(TARGET) --term

gui: $(TARGET)
	./$(TARGET) --gui

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build $(TARGET)
