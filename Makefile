CC = gcc
CFLAGS = -Wall -Wextra -Werror
LDFLAGS = -lm
TARGET = ../build/graph

SRCS = graph.c lexer.c parser.c plotter.c stack.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean