
CC = gcc
CFLAGS = -Wall -Wextra -Iheaders

# Tous les fichiers sources
SRC = $(wildcard src/*.c src/year/*.c src/age/*.c src/crash/*.c)

# Fichiers objets correspondants
OBJ = $(SRC:.c=.o)

# Nom de l'exécutable
EXEC = crashTech

# Compilation complète
all: $(EXEC)

# Création de l'exécutable
$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

# Compilation de chaque fichier C
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -f $(OBJ) $(EXEC) $(EXEC).exe

# Recompilation complète
rebuild: clean all

.PHONY: all clean rebuild
