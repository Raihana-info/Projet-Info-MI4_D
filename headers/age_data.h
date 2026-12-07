#ifndef AGE_DATA_H
#define AGE_DATA_H

#include "ligne.h"

// Un chaînon de la liste : toutes les victimes d'un même âge.
 // effectifs[t][g] = nombre de victimes de type t (0 inconnu, 1 conducteur,
 //2 passager, 3 piéton) et de genre g (0 inconnu, 1 masculin, 2 féminin). */
typedef struct noeud_age {
    int age;
    unsigned int effectifs[NB_TYPES_USAGER][NB_GENRES];
    struct noeud_age *suivant;
} noeud_age;

// La liste chaînée, triée par âge croissant 
typedef struct {
    noeud_age *tete;              // premier chaînon (le plus jeune), NULL si liste vide 
} liste_age;



// Lance le mode AGE_DATA sur le fichier de données donné.
//Renvoie 0 si tout s'est bien passé, 1 sinon. 
int lancer_mode_age(const char *chemin);

#endif
