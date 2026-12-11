#ifndef LIRE_H
#define LIRE_H

#include <stdio.h>

typedef struct {
    int annee;
    int id;
    char vehicule[20];
    int place;
    int type;
    int gravite;
    int genre;
    int naissance;
    int trajet;
} Ligne;


FILE *ouvrir(char *nom);
int lire(FILE *f, Ligne *l);
void viderLigne(void);
int saisir(void);

#endif

#endif
