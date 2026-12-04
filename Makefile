CC = gcc
CFLAGS = -Wall -Wextra -O2 -Iinclude
EXEC = crashTech

SRCS = src/main.c src/lecture_csv.c src/mode_annee.c src/mode_age.c src/mode_accident.c src/mode_bonus.c
OBJS = $(SRCS:.c=.o)

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(EXEC)

.PHONY: all clean