#ifndef AGE_H
#define AGE_H

#include "lire.h"

// Largeur de la plus grande barre de la pyramide
#define LARGEUR_BARRE 40

// Structure d'un element de la liste chainee
typedef struct Age {
    int age;
    int nb[3][4];
    struct Age *suivant;
} Age;

// Creation d'un element
Age *creerAge(void);

// Ajout d'une personne
Age *ajouterAge(Age *liste, Ligne l);

// Liberation de la liste
void libererAges(Age *liste);

// Menu de choix des statistiques
void choixAge(Age *liste);

// Comptage selon les filtres
int nombre(Age *p, int genre, int type);

// Affichage d'une barre
void barre(float pourcentage, float plus_grand);

// Affichage de la pyramide des ages
void afficherAge(Age *liste, int choix, int genre, int type);

// Traitement des donnees par age
void traiterAges(FILE *f);

#endif
#endif
