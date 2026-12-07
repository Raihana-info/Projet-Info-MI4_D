//
 //- ligne.h
 //- Constantes du projet et structure d'une ligne du fichier CSV.
// - Une ligne du fichier = une victime d'un accident.

#ifndef LIGNE_H
#define LIGNE_H

// Période couverte par les données 
#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES (ANNEE_MAX - ANNEE_MIN + 1)

// Plus grand id_collision accepté (8 chiffres, comme dans le sujet) 
#define ID_MAX 99999999

// Au-delà de cet âge, l'âge est considéré comme invalide 
#define AGE_MAX 120

// Nombre de valeurs possibles de chaque champ (case 0 = valeur inconnue) 
#define NB_GRAVITES 5      // 0 inconnu, 1 indemne, 2 tué, 3 blessé grave, 4 blessé léger 
#define NB_TYPES_USAGER 4  // 0 inconnu, 1 conducteur, 2 passager, 3 piéton 
#define NB_GENRES 3        // 0 inconnu, 1 masculin, 2 féminin 

// Taille de id_vehicule : 3 caractères + '\0' (ex : "1", "56", "A01") 
#define TAILLE_ID_VEHICULE 4

// Une ligne du fichier CSV, stockée avec de petits types pour économiser la mémoire 
typedef struct {
    short annee;                            // année de l'accident 
    short annee_naissance;                  // 0 si inconnue 
    unsigned int id_collision;              // numéro de l'accident dans son année 
    char id_vehicule[TAILLE_ID_VEHICULE];   // véhicule de la victime 
    unsigned char emplacement;              // place de la victime (1 conducteur, 2 passager avant, 10 piéton...) 
    unsigned char type_usager;              // 0..3, voir NB_TYPES_USAGER 
    unsigned char gravite;                  // 0..4, voir NB_GRAVITES 
    unsigned char genre;                    // 0..2, voir NB_GENRES 
    int trajet;                             // type de trajet (-1/0 inconnU, 1..5, 6 et plus autres) 
} ligne_csv;

#endif
