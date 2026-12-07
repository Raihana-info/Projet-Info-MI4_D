# Makefile de Crash Tech
#   make        compile le programme crashTech
#   make clean  supprime les fichiers générés par la compilation



CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -Iheaders
EXEC = crashTech
OBJECTS = src/main.o src/utilitaires.o src/lecteur_csv.o src/year_data.o src/age_data.o src/crash_data.o
 
all: $(EXEC)
 
$(EXEC): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJECTS)
 
src/main.o: src/main.c headers/year_data.h headers/age_data.h headers/crash_data.h
	$(CC) $(CFLAGS) -c src/main.c -o src/main.o
 
src/utilitaires.o: src/utilitaires.c headers/utilitaires.h
	$(CC) $(CFLAGS) -c src/utilitaires.c -o src/utilitaires.o
 
src/lecteur_csv.o: src/lecteur_csv.c headers/lecteur_csv.h headers/ligne.h headers/utilitaires.h
	$(CC) $(CFLAGS) -c src/lecteur_csv.c -o src/lecteur_csv.o
 
src/year_data.o: src/year_data.c headers/year_data.h headers/lecteur_csv.h headers/ligne.h headers/utilitaires.h
	$(CC) $(CFLAGS) -c src/year_data.c -o src/year_data.o
 
src/age_data.o: src/age_data.c headers/age_data.h headers/lecteur_csv.h headers/ligne.h headers/utilitaires.h
	$(CC) $(CFLAGS) -c src/age_data.c -o src/age_data.o
 
src/crash_data.o: src/crash_data.c headers/crash_data.h headers/lecteur_csv.h headers/ligne.h headers/utilitaires.h
	$(CC) $(CFLAGS) -c src/crash_data.c -o src/crash_data.o
 
clean:
	rm -f $(OBJECTS) $(EXEC)
 
.PHONY: all clean
 
