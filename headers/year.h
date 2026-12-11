#ifndef YEAR_H
#define YEAR_H
#include "lire.h"

// Structure contenant les statistiques d'une annee
typedef struct {
    int accidents;
    int indemnes;
    int morts;
    int graves;
    int legers;
} Annee;

// Initialisation du tableau des annees
void initialiser(Annee tab[20]);

// Comptage des accidents et des victimes
void compter(FILE *f, Annee tab[20]);

// Menu permettant de choisir une annee
void choixAnnee(Annee tab[20]);

// Traitement des donnees par annee
void traiterAnnees(FILE *f);

#endif
