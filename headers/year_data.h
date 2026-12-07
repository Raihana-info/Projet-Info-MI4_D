
 //mode_annee.h
 //Mode YEAR_DATA : statistiques par année.
 

#ifndef MODE_ANNEE_H
#define MODE_ANNEE_H

#include "ligne.h"

// Statistiques d'une année 
typedef struct {
    unsigned int accidents;         // nombre d'accidents (sans doublon) 
    unsigned int indemnes;          // victimes indemnes 
    unsigned int tues;              // victimes tuées 
    unsigned int blesses_graves;    // blessés graves 
    unsigned int blesses_legers;    // blessés légers 
    unsigned int non_renseignes;    // gravité absente ou inconnue 
} stats_annee;

int lancer_mode_annee(const char *chemin);

#endif





 
//#ifndef MODE_ANNEE_H
//#define MODE_ANNEE_H

//#include "ligne.h"

// Statistiques d'une année
//typedef struct {
 //   unsigned int accidents;                 // nombre d'accidents (sans doublon) 
  //  unsigned int victimes[NB_GRAVITES];     // victimes par gravité (case 0 = non renseignée) 
  //  unsigned int id_max;                    // plus grand numéro d'accident de l'année 
  //  unsigned char *vu;                      // vu[n] = 1 si l'accident n a déjà été compté 
//} stats_annee_t;

// Lance le mode YEAR_DATA sur le fichier de données donné.
 //Renvoie 0 si tout s'est bien passé, 1 sinon. 
//int lancer_mode_annee(const char *chemin);

//#endif
