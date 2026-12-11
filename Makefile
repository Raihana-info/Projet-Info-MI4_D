
CC = gcc
CFLAGS = -Wall -Wextra -Iheaders

SRC = $(wildcard src/*.c src/year/*.c src/age/*.c src/crash/*.c)


OBJ = $(SRC:.c=.o)


EXEC = crashTech


all: $(EXEC)


$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)


src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@


clean:
	rm -f $(OBJ) $(EXEC) $(EXEC).exe


rebuild: clean all

.PHONY: all clean rebuild
