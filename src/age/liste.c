#include <stdio.h>
#include <stdlib.h>
#include "age.h"

// Creation d'un element de la liste chainee
Age *creerAge(void) {
    Age *p;
    int i;
    int j;

    p = malloc(sizeof(Age));

    if (p == NULL) {
        printf("Erreur d'allocation.\n");
        exit(1);
    }

    p->age = 0;
    p->suivant = NULL;

    // Initialisation des compteurs
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            p->nb[i][j] = 0;
        }
    }

    return p;
}

// Ajout d'une personne dans la liste
Age *ajouterAge(Age *liste, Ligne l) {
    Age *p;
    Age *precedent;
    Age *nouveau;
    int age;
    int genre;
    int type;

    // Verification de l'annee de naissance
    if (l.naissance <= 0 || l.naissance > l.annee) {
        return liste;
    }

    age = l.annee - l.naissance;
    genre = l.genre;
    type = l.type;

    // Gestion des genres inconnus
    if (genre < 1 || genre > 2) {
        genre = 0;
    }

    // Gestion des types inconnus
    if (type < 1 || type > 3) {
        type = 0;
    }

    p = liste;
    precedent = NULL;

    // Recherche de l'age dans la liste
    while (p != NULL && p->age < age) {
        precedent = p;
        p = p->suivant;
    }

    // Si l'age existe deja
    if (p != NULL && p->age == age) {
        p->nb[genre][type]++;
        return liste;
    }

    // Creation d'un nouvel element
    nouveau = creerAge();
    nouveau->age = age;
    nouveau->nb[genre][type] = 1;
    nouveau->suivant = p;

    // Insertion dans la liste
    if (precedent == NULL) {
        liste = nouveau;
    }
    else {
        precedent->suivant = nouveau;
    }

    return liste;
}

// Liberation de la liste chainee
void libererAges(Age *liste) {
    Age *p;

    while (liste != NULL) {
        p = liste;
        liste = liste->suivant;
        free(p);
    }
}

// Traitement des donnees par age
void traiterAges(FILE *f) {
    Age *liste;
    Ligne l;

    liste = NULL;

    // Lecture du fichier CSV
    while (lire(f, &l) == 1) {
        liste = ajouterAge(liste, l);
    }

    choixAge(liste);

    libererAges(liste);
}
