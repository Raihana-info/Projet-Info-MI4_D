#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lire.h"

// Ouverture du fichier CSV
FILE *ouvrir(char *nom) {
    FILE *f;
    char texte[256];

    f = fopen(nom, "r");

    if (f == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier.\n");
        exit(1);
    }

    if (fgets(texte, 256, f) == NULL) {
        printf("Erreur : fichier vide ou illisible.\n");
        fclose(f);
        exit(1);
    }

    return f;
}

// Lecture des informations d'une ligne
int lire(FILE *f, Ligne *l) {
    char texte[256];
    int nb;

    if (fgets(texte, 256, f) != NULL) {

        nb = sscanf(texte, "%d;%d;%19[^;];%d;%d;%d;%d;%d;%d",
                    &l->annee,
                    &l->id,
                    l->vehicule,
                    &l->place,
                    &l->type,
                    &l->gravite,
                    &l->genre,
                    &l->naissance,
                    &l->trajet);

        if (nb == 9) {
            if (l->annee >= 2005 && l->annee <= 2024
                && l->id >= 0
                && l->gravite >= 0 && l->gravite <= 4) {
                return 1;
            }
        }

   
        printf("Erreur : ligne invalide dans le fichier CSV.\n");
        fclose(f);
        exit(1);
    }

 
    if (ferror(f)) {
        printf("Erreur pendant la lecture du fichier.\n");
        fclose(f);
        exit(1);
    }

    return 0;
}

// Jette la fin de la ligne saisie (si elle depasse la taille du tableau)
void viderLigne(void) {
    int c;

    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

// Saisie d'un entier par l'utilisateur
int saisir(void) {
    int choix;
    char texte[100];
    char c;

    while (1) {
        if (fgets(texte, 100, stdin) == NULL) {
            return 0;
        }

        // Ligne trop longue : le \n n'a pas tenu dans le tableau
        if (strlen(texte) == 99 && texte[98] != '\n') {
            viderLigne();
            printf("Saisie trop longue, recommencez : ");
        }
        else if (sscanf(texte, "%9d %c", &choix, &c) == 1) {
            return choix;
        }
        else {
            printf("Saisie invalide, recommencez : ");
        }
    }
}
