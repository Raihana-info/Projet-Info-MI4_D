#include <stdio.h>
#include <stdlib.h>
#include "crash.h"

// Creation d'un accident
Accident *creerAccident(void) {
    Accident *a = malloc(sizeof(Accident));

    if (a == NULL) {
        printf("Erreur : allocation de l'accident impossible.\n");
        exit(EXIT_FAILURE);
    }

    a->annee = 0;
    a->id = 0;
    a->hauteur = 1;
    a->vehicules = NULL;
    a->gauche = NULL;
    a->droite = NULL;

    return a;
}

// Creation de la cle avec l'annee et l'identifiant
long long cle(int annee, int id) {
    return annee * 10000000000LL + id;
}

// Calcul du maximum entre deux nombres
int maximum(int a, int b) {
    if (a > b) {
        return a;
    }

    return b;
}

// Recuperation de la hauteur d'un noeud
int hauteur(Accident *a) {
    if (a == NULL) {
        return 0;
    }

    return a->hauteur;
}

// Calcul de l'equilibre d'un noeud
int equilibre(Accident *a) {
    if (a == NULL) {
        return 0;
    }

    return hauteur(a->gauche) - hauteur(a->droite);
}

// Rotation droite
Accident *rotationDroite(Accident *a) {
    Accident *b = a->gauche;

    a->gauche = b->droite;
    b->droite = a;

    a->hauteur = 1 + maximum(hauteur(a->gauche),
                             hauteur(a->droite));

    b->hauteur = 1 + maximum(hauteur(b->gauche),
                             hauteur(b->droite));

    return b;
}

// Rotation gauche
Accident *rotationGauche(Accident *a) {
    Accident *b = a->droite;

    a->droite = b->gauche;
    b->gauche = a;

    a->hauteur = 1 + maximum(hauteur(a->gauche),
                             hauteur(a->droite));

    b->hauteur = 1 + maximum(hauteur(b->gauche),
                             hauteur(b->droite));

    return b;
}

// Insertion d'un accident dans l'AVL
Accident *inserer(Accident *racine, Ligne l) {

    // Si l'emplacement est vide, on cree un accident
    if (racine == NULL) {
        racine = creerAccident();

        racine->annee = l.annee;
        racine->id = l.id;

        ajouterVictime(racine, l);

        return racine;
    }

    long long nouvelleCle = cle(l.annee, l.id);
    long long cleRacine = cle(racine->annee, racine->id);

    // Recherche de l'emplacement de l'accident
    if (nouvelleCle < cleRacine) {
        racine->gauche = inserer(racine->gauche, l);
    }
    else if (nouvelleCle > cleRacine) {
        racine->droite = inserer(racine->droite, l);
    }
    else {
        // L'accident existe deja
        ajouterVictime(racine, l);
        return racine;
    }

    // Mise a jour de la hauteur
    racine->hauteur = 1 + maximum(hauteur(racine->gauche),
                                  hauteur(racine->droite));

    int eq = equilibre(racine);

    // Desequilibre a gauche
    if (eq > 1) {
        if (equilibre(racine->gauche) < 0) {
            racine->gauche = rotationGauche(racine->gauche);
        }

        return rotationDroite(racine);
    }

    // Desequilibre a droite
    if (eq < -1) {
        if (equilibre(racine->droite) > 0) {
            racine->droite = rotationDroite(racine->droite);
        }

        return rotationGauche(racine);
    }

    return racine;
}

// Recherche d'un accident dans l'AVL
Accident *chercher(Accident *racine, int annee, int id) {
    if (racine == NULL) {
        return NULL;
    }

    long long recherche = cle(annee, id);
    long long cleRacine = cle(racine->annee, racine->id);

    if (recherche < cleRacine) {
        return chercher(racine->gauche, annee, id);
    }

    if (recherche > cleRacine) {
        return chercher(racine->droite, annee, id);
    }

    return racine;
}

// Liberation de l'AVL
void libererAVL(Accident *racine) {
    if (racine != NULL) {
        libererAVL(racine->gauche);
        libererAVL(racine->droite);

        libererVehicules(racine->vehicules);

        free(racine);
    }
}
