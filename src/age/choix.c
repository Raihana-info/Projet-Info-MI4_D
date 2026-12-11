#include <stdio.h>
#include "age.h"

// Menu des statistiques par age
void choixAge(Age *liste) {
    int choix;
    int genre;
    int type;

    while (1) {
        printf("\n===== PYRAMIDE DES AGES =====\n");
        printf("1. Affichage par genre\n");
        printf("2. Affichage par type d'usager\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");

        choix = saisir();

        if (choix == 0) {
            return;
        }

        if (choix == 1 || choix == 2) {

            printf("\n0. Tous les genres\n");
            printf("1. Homme\n");
            printf("2. Femme\n");
            printf("Choisissez un genre : ");

            genre = saisir();

            printf("\n0. Tous les usagers\n");
            printf("1. Conducteur\n");
            printf("2. Passager\n");
            printf("3. Pieton\n");
            printf("Choisissez un type : ");

            type = saisir();

            // Verification des choix
            if (genre < 0 || genre > 2
                || type < 0 || type > 3) {
                printf("Erreur : filtre invalide.\n");
            }
            else {
                afficherAge(liste, choix, genre, type);
            }
        }
        else {
            printf("Erreur : choix invalide.\n");
        }
    }
}
