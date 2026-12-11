

#include <stdio.h>
#include <string.h>
#include "lire.h"
#include "year.h"
#include "age.h"
#include "crash.h"

int main(int argc, char *argv[]) {
    FILE *f;

    if (argc != 3) {
        printf("Erreur : deux arguments sont attendus.\n");
        return 1;
    }
    if (strcmp(argv[1], "YEAR_DATA") != 0
        && strcmp(argv[1], "AGE_DATA") != 0
        && strcmp(argv[1], "CRASH_DATA") != 0) {
        printf("Erreur : traitement inconnu.\n");
        return 1;
    }

    f = ouvrir(argv[2]);

    if (strcmp(argv[1], "YEAR_DATA") == 0) {
        traiterAnnees(f);
    }

    else if (strcmp(argv[1], "AGE_DATA") == 0) {
        traiterAges(f);
    }
+
    else if (strcmp(argv[1], "CRASH_DATA") == 0) {
        traiterAccidents(f);
    }

    fclose(f);

    return 0;
}
