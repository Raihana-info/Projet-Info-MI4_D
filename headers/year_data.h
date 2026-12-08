
#ifndef MODE_ANNEE_H
#define MODE_ANNEE_H

#include "ligne.h"


typedef struct {
    int accidents;        
    int indemnes;         
    int tues;             
    int blesses_graves;    
    int blesses_legers;    
    int non_renseignes;  
} stats_annee;

int lancer_mode_annee(char *chemin);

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
