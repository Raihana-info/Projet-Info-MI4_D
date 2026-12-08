#ifndef LIGNE_H
#define LIGNE_H


#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES (ANNEE_MAX - ANNEE_MIN + 1)


#define ID_MAX 99999999

 
#define AGE_MAX 120


#define NB_GRAVITES 5      
#define NB_TYPES_USAGER 4  
#define NB_GENRES 3       

 
#define TAILLE_ID_VEHICULE 4


typedef struct {
    short annee;
    short annee_naissance;                 
    int id_collision;              
    char id_vehicule[TAILLE_ID_VEHICULE];   
    int emplacement;             
    int type_usager;            
    int gravite;                  
    int genre;                    
    int trajet;                       
} ligne_csv;

#endif

