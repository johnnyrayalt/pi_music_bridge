CC		= gcc
CFLAGS	= -02 -Wall -Wextra $(shell pkg-config --cflags dbus-1 libcurl libcjson libmosquitto mpv sdl2 SDL2_image SDL2_ttf)
LDFLAGS	= $(shell pkg-config --libs dbus-1 libcurl libcjson libmosquitto mpv sdl2 SDL2_image SDL_ttf) -lpthread

SRC		= main.c media.c backend.c ui.c
OBJS	= $(SRCS:.c=.o)
TARGET	= pi_music_bridge

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET) $(LDFLAGS)

%.o: %.c config.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
