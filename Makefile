CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -std=c17 -Isrc
PKG_CONFIG ?= pkg-config

RAYLIB_DIR := external/raylib
RAYLIB_LIB := $(RAYLIB_DIR)/src/libraylib.a

ifneq ($(wildcard $(RAYLIB_DIR)/src/raylib.h),)
RAYLIB_CFLAGS := -I$(RAYLIB_DIR)/src
RAYLIB_LIBS := $(RAYLIB_LIB) -lm -lpthread -ldl -lrt -lX11
USE_SUBMODULE := 1
else
RAYLIB_CFLAGS := $(shell $(PKG_CONFIG) --cflags raylib 2>/dev/null)
RAYLIB_LIBS := $(shell $(PKG_CONFIG) --libs raylib 2>/dev/null)
USE_SUBMODULE := 0
endif

TARGET := gomoku
SRC := $(wildcard src/*.c)
OBJ := $(SRC:src/%.c=build/%.o)
DEP := $(OBJ:.o=.d)

.PHONY: all term gui run clean distclean

all: $(TARGET)

ifeq ($(USE_SUBMODULE),1)
$(RAYLIB_LIB):
	$(MAKE) -C $(RAYLIB_DIR)/src

$(TARGET): $(OBJ) $(RAYLIB_LIB)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(RAYLIB_LIBS)
else
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $(OBJ) $(RAYLIB_LIBS)
endif

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) $(RAYLIB_CFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p build

-include $(DEP)

term: $(TARGET)
	./$(TARGET) --term

gui: $(TARGET)
	./$(TARGET) --visual

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf build $(TARGET)

distclean: clean
ifeq ($(USE_SUBMODULE),1)
	$(MAKE) -C $(RAYLIB_DIR)/src clean
endif
