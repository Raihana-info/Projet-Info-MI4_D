#ifndef LIRE_H
#define LIRE_H

#include <stdio.h>

// Structure correspondant a une ligne du fichier CSV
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

// Ouverture du fichier CSV
FILE *ouvrir(char *nom);

// Lecture d'une ligne du fichier
int lire(FILE *f, Ligne *l);

// Saisie d'un entier par l'utilisateur
int saisir(void);

#endif
