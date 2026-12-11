#include <stdio.h>
#include "crash.h"

// Affichage du genre de la victime
void afficherGenre(int genre) {
    switch (genre) {
        case 1:
            printf("Masculin");
            break;
        case 2:
            printf("Feminin");
            break;
        default:
            printf("Non renseigne");
    }
}

// Affichage du type de victime
void afficherType(int type) {
    switch (type) {
        case 1:
            printf("Conducteur");
            break;
        case 2:
            printf("Passager");
            break;
        case 3:
            printf("Pieton");
            break;
        default:
            printf("Non renseigne");
    }
}

// Affichage de la gravite
void afficherGravite(int gravite) {
    switch (gravite) {
        case 1:
            printf("Indemne");
            break;
        case 2:
            printf("Tue");
            break;
        case 3:
            printf("Blesse grave");
            break;
        case 4:
            printf("Blesse leger");
            break;
        default:
            printf("Non renseigne");
    }
}

// Affichage du type de trajet
void afficherTrajet(int trajet) {
    switch (trajet) {
        case -1:
        case 0:
            printf("Non renseigne");
            break;
        case 1:
            printf("Domicile - travail");
            break;
        case 2:
            printf("Domicile - ecole");
            break;
        case 3:
            printf("Courses");
            break;
        case 4:
            printf("Deplacement professionnel");
            break;
        case 5:
            printf("Loisirs");
            break;
        default:
            printf("Autre");
    }
}

// Affichage des informations d'un accident
void afficherAccident(Accident *a) {
    Vehicule *vehicule = a->vehicules;
    int numeroVehicule = 1;

    printf("\n========================================\n");
    printf("           ACCIDENT TROUVE\n");
    printf("========================================\n");
    printf("Annee : %d\n", a->annee);
    printf("Identifiant : %08d\n", a->id);

    // Parcours des vehicules
    while (vehicule != NULL) {
        printf("\n----------------------------------------\n");
        printf("Vehicule %d\n", numeroVehicule);
        printf("Identifiant : %s\n", vehicule->id);

        printf("Trajet : ");
        afficherTrajet(vehicule->trajet);
        printf("\n");

        Victime *victime = vehicule->victimes;
        int numeroVictime = 1;

        // Parcours des victimes du vehicule
        while (victime != NULL) {
            printf("\n  Victime %d\n", numeroVictime);

            if (victime->age >= 0) {
                printf("  Age : %d ans\n", victime->age);
            }
            else {
                printf("  Age : Non renseigne\n");
            }

            printf("  Genre : ");
            afficherGenre(victime->genre);

            printf("\n  Type : ");
            afficherType(victime->type);

            printf("\n  Gravite : ");
            afficherGravite(victime->gravite);

            printf("\n");

            victime = victime->suivant;
            numeroVictime++;
        }

        vehicule = vehicule->suivant;
        numeroVehicule++;
    }

    printf("\n========================================\n");
}

// Menu de recherche des accidents
void choixAccident(Accident *racine) {
    int annee;
    int id;
    Accident *a;

    do {
        printf("\n========== CRASH_DATA ==========\n");
        printf("Entrez une annee entre 2005 et 2024\n");
        printf("0 pour quitter\n");
        printf("Votre choix : ");

        annee = saisir();

        if (annee != 0) {
            if (annee < 2005 || annee > 2024) {
                printf("Erreur : annee invalide.\n");
            }
            else {
                printf("Identifiant de l'accident : ");
                id = saisir();

                if (id < 0) {
                    printf("Erreur : identifiant invalide.\n");
                }
                else {
                    a = chercher(racine, annee, id);

                    if (a == NULL) {
                        printf("\nAucun accident trouve.\n");
                    }
                    else {
                        afficherAccident(a);
                    }
                }
            }
        }

    } while (annee != 0);

    printf("\nFin de la consultation.\n");
}

// Traitement des donnees du fichier CSV
void traiterAccidents(FILE *f) {
    Accident *racine = NULL;
    Ligne l;

    printf("Chargement des accidents...\n");

    // Lecture du fichier et construction de l'AVL
    while (lire(f, &l)) {
        racine = inserer(racine, l);
    }

    printf("Chargement termine.\n");

    // Menu de recherche
    choixAccident(racine);

    // Liberation de toute la memoire
    libererAVL(racine);
}
