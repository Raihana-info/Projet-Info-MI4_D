#ifndef YEAR_H
#define YEAR_H
#include "lire.h"


typedef struct {
    int accidents;
    int indemnes;
    int morts;
    int graves;
    int legers;
} Annee;


void initialiser(Annee tab[20]);
void compter(FILE *f, Annee tab[20]);
void choixAnnee(Annee tab[20]);
void traiterAnnees(FILE *f);

#endif
