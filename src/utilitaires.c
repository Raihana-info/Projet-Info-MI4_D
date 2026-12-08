
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utilitaires.h"

#define TAILLE_SAISIE 64   // une saisie correcte est un petit nombre 


void erreur_fatale(char *message) {
    fprintf(stderr, "Erreur : %s\n", message);
    exit(1);
}


void vider_ligne(void)
{
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}


 int demander_entier(char *question, int min, int max, int *valeur) {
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






























