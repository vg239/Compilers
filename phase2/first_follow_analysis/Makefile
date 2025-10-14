CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99

SRCS = grammar.c first_follow.c c_grammar.c
OBJS = $(SRCS:.c=.o)
EXEC = first_follow_analyzer

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(EXEC)

.PHONY: all clean
