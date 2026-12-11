#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include "year.h"

// Initialisation du tableau des 20 annees
void initialiser(Annee tab[20]) {
    int i;

    for (i = 0; i < 20; i++) {
        tab[i].accidents = 0;
        tab[i].indemnes = 0;
        tab[i].morts = 0;
        tab[i].graves = 0;
        tab[i].legers = 0;
    }
}

// Comptage des accidents et des victimes
void compter(FILE *f, Annee tab[20]) {
    Ligne l;
    int i;
    int j;
    int *vus[20];
    int tailles[20];
    int *temp;
    int taille;

    // Initialisation des tableaux d'identifiants
    for (i = 0; i < 20; i++) {
        vus[i] = NULL;
        tailles[i] = 0;
    }

    while (lire(f, &l) == 1) {

        i = l.annee - 2005;

        // Agrandissement du tableau si necessaire
        if (l.id >= tailles[i]) {

            // Verification de la taille du tableau
            if (l.id > INT_MAX - 1000) {
                printf("Erreur : identifiant trop grand.\n");

                for (j = 0; j < 20; j++) {
                    free(vus[j]);
                }

                fclose(f);
                exit(1);
            }

            taille = l.id + 1000;

            temp = realloc(vus[i], taille * sizeof(int));

            if (temp == NULL) {
                printf("Erreur d'allocation.\n");

                for (j = 0; j < 20; j++) {
                    free(vus[j]);
                }

                fclose(f);
                exit(1);
            }

            vus[i] = temp;

            for (j = tailles[i]; j < taille; j++) {
                vus[i][j] = 0;
            }

            tailles[i] = taille;
        }

        // On compte chaque accident une seule fois
        if (vus[i][l.id] == 0) {
            tab[i].accidents++;
            vus[i][l.id] = 1;
        }

        // Comptage selon la gravite
        if (l.gravite == 1) {
            tab[i].indemnes++;
        }
        else if (l.gravite == 2) {
            tab[i].morts++;
        }
        else if (l.gravite == 3) {
            tab[i].graves++;
        }
        else if (l.gravite == 4) {
            tab[i].legers++;
        }
    }

    // Liberation de la memoire
    for (i = 0; i < 20; i++) {
        free(vus[i]);
    }
}

// Traitement des statistiques par annee
void traiterAnnees(FILE *f) {
    Annee tab[20];

    initialiser(tab);
    compter(f, tab);
    choixAnnee(tab);
}
