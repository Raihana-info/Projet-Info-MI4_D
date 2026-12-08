
#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include "ligne.h"


typedef struct victime {
    short age;       
    short genre;   
    short gravite;      
    short type_usager;  
    struct victime *suivante;
} victime;

typedef struct vehicule {
    char id[TAILLE_ID_VEHICULE];   
    short trajet;
    struct vehicule *suivant;
    victime *victimes;
} vehicule;

typedef struct noeud_accident {
    int cle;            
    short hauteur;         
    struct noeud_accident *gauche;
    struct noeud_accident *droite;
    vehicule *vehicules;
} noeud_accident;


int lancer_mode_accident(char *chemin);

#endif
