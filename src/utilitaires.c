//
 // utilitaires.c
 // Petits outils communs a tous les modules.
 
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utilitaires.h"

#define TAILLE_SAISIE 64   // une saisie correcte est un petit nombre 

// Affiche le message d'erreur et arrete le programme avec le code 1.
// Le sujet n'impose pas de liberer la memoire en cas d'erreur. 
void erreur_fatale(const char *message) {
    fprintf(stderr, "Erreur : %s\n", message);
    exit(1);
}

// Jette la fin de la ligne en cours de saisie 
void vider_ligne(void)
{
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

// Pose la question et lit un nombre entier au clavier, compris entre min et max.
 // Redemande tant que la saisie est invalide.
 // Renvoie 1 et met le nombre dans *valeur si la saisie est correcte.
 // Renvoie 0 si la saisie est terminee (Ctrl-D) : il n'y a plus rien a lire.
 // Dans le sscanf : %9d = 9 chiffres au plus (evite un nombre trop grand pour un int),
 // %c doit ne rien trouver apres le nombre (refuse "12abc"). 

 int demander_entier(const char *question, int min, int max, int *valeur) {
    char saisie[TAILLE_SAISIE];
    char en_trop;
    int lu;

    while (1) {
        printf("%s", question);
        if (fgets(saisie, TAILLE_SAISIE, stdin) == NULL) return 0;
        if (strlen(saisie) == TAILLE_SAISIE - 1 && saisie[TAILLE_SAISIE - 2] != '\n') {
            vider_ligne();   // saisie trop longue : le reste serait lu a la question suivante 
            printf("Saisie trop longue.\n");
        } 
        else if (sscanf(saisie, "%9d %c", &lu, &en_trop) != 1) printf("Saisie invalide : tapez un nombre entier.\n");
        else if (lu < min || lu > max) printf("Le nombre doit etre compris entre %d et %d.\n", min, max);
        else {
            *valeur = lu;
            return 1;
        }
    }
}






























