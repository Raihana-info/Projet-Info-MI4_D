#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crash.h"

// Creation d'une victime
Victime *creerVictime(void) {
    Victime *v = malloc(sizeof(Victime));

    if (v == NULL) {
        printf("Erreur : allocation de la victime impossible.\n");
        exit(EXIT_FAILURE);
    }

    v->age = -1;
    v->genre = 0;
    v->type = 0;
    v->gravite = 0;
    v->suivant = NULL;

    return v;
}

// Creation d'un vehicule
Vehicule *creerVehicule(void) {
    Vehicule *v = malloc(sizeof(Vehicule));

    if (v == NULL) {
        printf("Erreur : allocation du vehicule impossible.\n");
        exit(EXIT_FAILURE);
    }

    v->id[0] = '\0';
    v->trajet = 0;
    v->victimes = NULL;
    v->suivant = NULL;

    return v;
}

// Ajout d'une victime dans un accident
void ajouterVictime(Accident *a, Ligne l) {
    Vehicule *vehicule = a->vehicules;

 
    while (vehicule != NULL &&
           strcmp(vehicule->id, l.vehicule) != 0) {
        vehicule = vehicule->suivant;
    }

 
    if (vehicule == NULL) {
        vehicule = creerVehicule();

        strcpy(vehicule->id, l.vehicule);

       
        vehicule->suivant = a->vehicules;
        a->vehicules = vehicule;
    }


    if (l.type == 1) {
        vehicule->trajet = l.trajet;
    }

  
    Victime *victime = creerVictime();

   
    if (l.naissance > 0 && l.naissance <= l.annee) {
        victime->age = l.annee - l.naissance;
    }

    victime->genre = l.genre;
    victime->type = l.type;
    victime->gravite = l.gravite;

    victime->suivant = vehicule->victimes;
    vehicule->victimes = victime;
}

// Liberation des vehicules et de leurs victimes
void libererVehicules(Vehicule *liste) {
    while (liste != NULL) {
        Vehicule *suivant = liste->suivant;
        Victime *victime = liste->victimes;

        while (victime != NULL) {
            Victime *temp = victime->suivant;

            free(victime);
            victime = temp;
        }

       
        free(liste);
        liste = suivant;
    }
}
