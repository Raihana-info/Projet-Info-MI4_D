
 // mode_accident.h
 // Mode CRASH_DATA : recherche d'un accident par son année et son numéro.

#ifndef CRASH_DATA_H
#define CRASH_DATA_H

#include "ligne.h"

// Une victime d'un véhicule (petits types : il y en a plus de 2,8 millions) 
typedef struct victime {
    unsigned char age;          // âge au moment de l'accident, AGE_INCONNU si inconnu 
    unsigned char genre;        // 0 inconnu, 1 masculin, 2 féminin 
    unsigned char gravite;      // 0 inconnue, 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger 
    unsigned char type_usager;  // 0 inconnu, 1 conducteur, 2 passager, 3 piéton 
    struct victime *suivante;
} victime;

// Un véhicule d'un accident, avec la liste de ses victimes 
typedef struct vehicule {
    char id[TAILLE_ID_VEHICULE];    // identifiant du véhicule (ex : "1", "A01") 
    unsigned char trajet;           // 0 non renseigné, 1 à 5 comme le sujet, 6 autre 
    struct vehicule *suivant;
    victime *victimes;
} vehicule;

// Un accident = un nœud de l'AVL, avec la liste de ses véhicules 
typedef struct noeud_accident {
    unsigned int cle;               // clé de recherche : année et numéro réunis dans un seul nombre 
    unsigned char hauteur;          // hauteur du sous-arbre (1 pour une feuille) 
    struct noeud_accident *gauche;
    struct noeud_accident *droite;
    vehicule *vehicules;
} noeud_accident;

// Lance le mode CRASH_DATA sur le fichier de données donné.
 // Renvoie 0 si tout s'est bien passé, 1 sinon. 
int lancer_mode_accident(const char *chemin);

#endif
