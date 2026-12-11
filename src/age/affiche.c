#include <stdio.h>
#include "age.h"

// Comptage des personnes selon les filtres
int nombre(Age *p, int genre, int type) {
    int i;
    int j;
    int total = 0;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            if ((genre == 0 || genre == i)
                && (type == 0 || type == j)) {
                total = total + p->nb[i][j];
            }
        }
    }

    return total;
}

// Affichage d'une barre proportionnelle : la plus grande valeur fait LARGEUR_BARRE
void barre(float pourcentage, float plus_grand) {
    int i;
    int nb;

    nb = (int)(LARGEUR_BARRE * pourcentage / plus_grand);
    
    if (pourcentage > 0 && nb == 0) {
        nb = 1;
    }

    for (i = 0; i < nb; i++) {
        printf("#");
    }
    for (i = nb; i < LARGEUR_BARRE; i++) {
        printf(" ");
    }
}

void afficherAge(Age *liste, int choix, int genre, int type) {
    Age *p;
    int total = 0;
    int nb;
    int inconnu;
    float pourcentage;
    float plus_grand = 0;

    p = liste;

    while (p != NULL) {
        total = total + nombre(p, genre, type);
        p = p->suivant;
    }

    if (total == 0) {
        printf("Aucune personne trouvee.\n");
        return;
    }

    p = liste;
    while (p != NULL) {
        pourcentage = 100.0 * nombre(p, genre, type) / total;
        if (pourcentage > plus_grand) {
            plus_grand = pourcentage;
        }
        p = p->suivant;
    }

    printf("\n===== RESULTATS =====\n");
    printf("Nombre de personnes : %d\n\n", total);

    p = liste;

    while (p != NULL) {
        nb = nombre(p, genre, type);

        if (nb > 0) {
            pourcentage = 100.0 * nb / total;

            printf("%3d ans |", p->age);
            barre(pourcentage, plus_grand);
            printf("| %5.2f %%", pourcentage);

           
            if (choix == 1) {

                if (genre == 0 || genre == 1) {
                    printf(" | H : %.2f %%",
                        100.0 * nombre(p, 1, type) / total);
                }

                if (genre == 0 || genre == 2) {
                    printf(" | F : %.2f %%",
                        100.0 * nombre(p, 2, type) / total);
                }

                if (genre == 0) {
                    inconnu = nb - nombre(p, 1, type)
                                 - nombre(p, 2, type);

                    printf(" | Inconnus : %.2f %%",
                        100.0 * inconnu / total);
                }
            }

           
            if (choix == 2) {

                if (type == 0 || type == 1) {
                    printf(" | Conducteurs : %.2f %%",
                        100.0 * nombre(p, genre, 1) / total);
                }

                if (type == 0 || type == 2) {
                    printf(" | Passagers : %.2f %%",
                        100.0 * nombre(p, genre, 2) / total);
                }

                if (type == 0 || type == 3) {
                    printf(" | Pietons : %.2f %%",
                        100.0 * nombre(p, genre, 3) / total);
                }

              
                if (type == 0) {
                    inconnu = nb - nombre(p, genre, 1)
                                 - nombre(p, genre, 2)
                                 - nombre(p, genre, 3);

                    printf(" | Inconnus : %.2f %%",
                        100.0 * inconnu / total);
                }
            }

            printf("\n");
        }

        p = p->suivant;
    }
}
