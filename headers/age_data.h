#ifndef AGE_DATA_H
#define AGE_DATA_H

#include "ligne.h"


typedef struct noeud_age {
    int age;
    unsigned int effectifs[NB_TYPES_USAGER][NB_GENRES];
    struct noeud_age *suivant;
} noeud_age;


typedef struct {
    noeud_age *tete;              
} liste_age;


 
int lancer_mode_age(const char *chemin);

#endif
