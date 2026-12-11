

#include <stdio.h>
#include <string.h>
#include "lire.h"
#include "year.h"
#include "age.h"
#include "crash.h"

int main(int argc, char *argv[]) {
    FILE *f;

    // Verification du nombre d'arguments
    if (argc != 3) {
        printf("Erreur : deux arguments sont attendus.\n");
        return 1;
    }

    // Verification du traitement choisi
    if (strcmp(argv[1], "YEAR_DATA") != 0
        && strcmp(argv[1], "AGE_DATA") != 0
        && strcmp(argv[1], "CRASH_DATA") != 0) {
        printf("Erreur : traitement inconnu.\n");
        return 1;
    }

    // Ouverture du fichier CSV
    f = ouvrir(argv[2]);

    // Traitement par annee
    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        traiterAnnees(f);
    }

    // Traitement par age
    else if (strcmp(argv[1], "AGE_DATA") == 0) {
        traiterAges(f);
    }

    // Traitement par accident
    else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        traiterAccidents(f);
    }

    // Fermeture du fichier
    fclose(f);

    return 0;
}
