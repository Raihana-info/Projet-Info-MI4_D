#ifndef AGE_H
#define AGE_H

#include "lire.h"


#define LARGEUR_BARRE 40


typedef struct Age {
    int age;
    int nb[3][4];
    struct Age *suivant;
} Age;


Age *creerAge(void);
Age *ajouterAge(Age *liste, Ligne l);
void libererAges(Age *liste);
void choixAge(Age *liste);
int nombre(Age *p, int genre, int type);
void barre(float pourcentage, float plus_grand);
void afficherAge(Age *liste, int choix, int genre, int type);
void traiterAges(FILE *f);

#endif

