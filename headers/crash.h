#ifndef CRASH_H
#define CRASH_H
#include "lire.h"


typedef struct Victime {
    int age;
    int genre;
    int type;
    int gravite;
    struct Victime *suivant;
} Victime;


typedef struct Vehicule {
    char id[20];
    int trajet;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;


typedef struct Accident {
    int annee;
    int id;
    int hauteur;
    Vehicule *vehicules;
    struct Accident *gauche;
    struct Accident *droite;
} Accident;


Victime *creerVictime(void);
Vehicule *creerVehicule(void);
Accident *creerAccident(void);


void ajouterVictime(Accident *a, Ligne l);

Accident *inserer(Accident *racine, Ligne l);

Accident *chercher(Accident *racine, int annee, int id);

void libererVehicules(Vehicule *liste);

void libererAVL(Accident *racine);

void choixAccident(Accident *racine);

// Traitement des donnees des accidents
void traiterAccidents(FILE *f);

#endif
