all: crashTech

# Compilation du main
src/main.o: src/main.c headers/lire.h headers/year.h headers/age.h headers/crash.h
	gcc -Iheaders -o src/main.o -c src/main.c

# Compilation de la lecture
src/lire.o: src/lire.c headers/lire.h
	gcc -Iheaders -o src/lire.o -c src/lire.c

# Compilation du mode YEAR_DATA
src/year/compter.o: src/year/compter.c headers/year.h headers/lire.h
	gcc -Iheaders -o src/year/compter.o -c src/year/compter.c

src/year/choix.o: src/year/choix.c headers/year.h headers/lire.h
	gcc -Iheaders -o src/year/choix.o -c src/year/choix.c

# Compilation du mode AGE_DATA
src/age/liste.o: src/age/liste.c headers/age.h headers/lire.h
	gcc -Iheaders -o src/age/liste.o -c src/age/liste.c

src/age/choix.o: src/age/choix.c headers/age.h headers/lire.h
	gcc -Iheaders -o src/age/choix.o -c src/age/choix.c

src/age/affiche.o: src/age/affiche.c headers/age.h headers/lire.h
	gcc -Iheaders -o src/age/affiche.o -c src/age/affiche.c

# Compilation du mode CRASH_DATA
src/crash/avl.o: src/crash/avl.c headers/crash.h headers/lire.h
	gcc -Iheaders -o src/crash/avl.o -c src/crash/avl.c

src/crash/liste.o: src/crash/liste.c headers/crash.h headers/lire.h
	gcc -Iheaders -o src/crash/liste.o -c src/crash/liste.c

src/crash/choix.o: src/crash/choix.c headers/crash.h headers/lire.h
	gcc -Iheaders -o src/crash/choix.o -c src/crash/choix.c

# Assemblage des fichiers objets
crashTech: src/main.o src/lire.o src/year/compter.o src/year/choix.o src/age/liste.o src/age/choix.o src/age/affiche.o src/crash/avl.o src/crash/liste.o src/crash/choix.o
	gcc src/*.o src/year/*.o src/age/*.o src/crash/*.o -o crashTech

# Nettoyage
clean:
	rm -f crashTech crashTech.exe
	rm -f src/*.o
	rm -f src/year/*.o
	rm -f src/age/*.o
	rm -f src/crash/*.o
