#include <stdio.h>
#include "year.h"

// Menu de choix d'une annee
void choixAnnee(Annee tab[20]) {
    int annee;
    int i;

    while (1) {
        printf("\n===== STATISTIQUES PAR ANNEE =====\n");
        printf("Choisissez une annee entre 2005 et 2024.\n");
        printf("0 pour quitter.\n");
        printf("Votre choix : ");

        annee = saisir();

        // Arret du menu
        if (annee == 0) {
            return;
        }

        // Verification de l'annee choisie
        if (annee >= 2005 && annee <= 2024) {
            i = annee - 2005;

            // Affichage des statistiques
            printf("\n===== ANNEE %d =====\n", annee);
            printf("Nombre d'accidents : %d\n", tab[i].accidents);
            printf("Nombre d'indemnes : %d\n", tab[i].indemnes);
            printf("Nombre de morts : %d\n", tab[i].morts);
            printf("Nombre de blesses graves : %d\n", tab[i].graves);
            printf("Nombre de blesses legers : %d\n", tab[i].legers);
        }
        else {
            printf("Erreur : annee invalide.\n");
        }
    }
}
