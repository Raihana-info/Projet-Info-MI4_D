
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
