CC := gcc
CFLAGS := -std=c23 -g3 -O0 -Wall -Wextra -Wpedantic -Iinclude

APP := app.exe

APP_SOURCES := \
	src/list.c \
	main.c

HEADERS := \
	include/list.h

.PHONY: all run clean

all: $(APP)

$(APP): $(APP_SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(APP_SOURCES) -o $@

run: $(APP)
	./$(APP)

clean:
	$(RM) $(APP)