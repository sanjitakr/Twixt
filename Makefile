CC = gcc
CFLAGS = -Wall -I./include -g
SRCS = src/main.c src/game_state.c src/constraints.c
OBJS = $(SRCS:.c=.o)
TARGET = twixt
all: $(TARGET)
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	rm -f $(OBJS) $(TARGET)