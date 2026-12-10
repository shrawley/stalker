# Linux / POSIX build (GCC or Clang).
# For MS-DOS, use build.bat with Borland Turbo C++ 3.01.

CC      = gcc
CFLAGS  ?= -std=c99 -O2 -Wall -Wextra
# Defined here (not only in platform.h) because str.c includes <stdio.h>
# before platform.h, which would otherwise hide nanosleep/struct timespec.
CPPFLAGS += -D_POSIX_C_SOURCE=199309L
LDFLAGS ?=

TARGET  = stalker
SRC     = src/stalker.c src/proc.c src/str.c
OBJ     = $(SRC:.c=.o)
HDR     = src/stalk.h src/platform.h

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $(OBJ)

src/%.o: src/%.c $(HDR)
	$(CC) $(CPPFLAGS) $(CFLAGS) -c -o $@ $<

clean:
	rm -f $(TARGET) $(OBJ)

.PHONY: all clean
