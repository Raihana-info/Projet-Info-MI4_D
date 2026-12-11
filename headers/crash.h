#ifndef CRASH_H
#define CRASH_H
#include "lire.h"

// Structure d'une victime
typedef struct Victime {
    int age;
    int genre;
    int type;
    int gravite;
    struct Victime *suivant;
} Victime;

// Structure d'un vehicule
typedef struct Vehicule {
    char id[20];
    int trajet;
    Victime *victimes;
    struct Vehicule *suivant;
} Vehicule;

// Structure d'un accident dans l'AVL
typedef struct Accident {
    int annee;
    int id;
    int hauteur;
    Vehicule *vehicules;
    struct Accident *gauche;
    struct Accident *droite;
} Accident;

// Creation des structures
Victime *creerVictime(void);
Vehicule *creerVehicule(void);
Accident *creerAccident(void);

// Ajout d'une victime et de son vehicule
void ajouterVictime(Accident *a, Ligne l);

// Insertion d'un accident dans l'AVL
Accident *inserer(Accident *racine, Ligne l);

// Recherche d'un accident
Accident *chercher(Accident *racine, int annee, int id);

// Liberation des listes chainees
void libererVehicules(Vehicule *liste);

// Liberation de l'AVL
void libererAVL(Accident *racine);

// Menu de recherche des accidents
void choixAccident(Accident *racine);

// Traitement des donnees des accidents
void traiterAccidents(FILE *f);

#endif
