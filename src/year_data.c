#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"
#include "lecteur_csv.h"
#include "utilitaires.h"

#define COEF_ANNEE (ID_MAX + 1)    
#define CAPACITE_DEPART 1000       


void initialiser(stats_annee stats[]) {
    int i;

    for (i = 0; i < NB_ANNEES; i++) {
        stats[i].accidents = 0;
        stats[i].indemnes = 0;
        stats[i].tues = 0;
        stats[i].blesses_graves = 0;
        stats[i].blesses_legers = 0;
        stats[i].non_renseignes = 0;
    }
}


int comparer(const void *a, const void *b)
{
    unsigned int x = *(const unsigned int *)a;
    unsigned int y = *(const unsigned int *)b;

    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}


void compter_victime(stats_annee *s, int gravite)
{
    switch (gravite) {
    case 1:
        s->indemnes++;
        break;
    case 2:
        s->tues++;
        break;
    case 3:
        s->blesses_graves++;
        break;
    case 4:
        s->blesses_legers++;
        break;
    default:
        s->non_renseignes++;
        break;
    }
}


int compter_lignes(char *chemin) {
    lecteur_csv lecteur = csv_ouvrir(chemin);
    ligne_csv ligne;
    int nb_lignes = 0;

    while (csv_lire_ligne(&lecteur, &ligne)) {
        nb_lignes++;
    }
    fclose(lecteur.fichier);
    return nb_lignes;
}


int lire_fichier_annee(char *chemin, stats_annee stats[], int cles[], int nb_cles)
{
    lecteur_csv lecteur = csv_ouvrir(chemin);
    ligne_csv ligne;
    int taille = 0;

    while (taille < nb_cles && csv_lire_ligne(&lecteur, &ligne)) {
        compter_victime(&stats[ligne.annee - ANNEE_MIN], ligne.gravite);
        cles[taille] = (ligne.annee - ANNEE_MIN) * COEF_ANNEE + ligne.id_collision;
        taille++;
    }
    fclose(lecteur.fichier);
    return taille;
}

void compter_accidents(stats_annee stats[], int cles[], int nb_cles)
{
    int i;

    if (nb_cles > 1) {
        qsort(cles, nb_cles, sizeof(int), comparer);
    }
    for (i = 0; i < nb_cles; i++) {
        if (i == 0 || cles[i] != cles[i - 1]) {
            stats[cles[i] / COEF_ANNEE].accidents++;
        }
    }
}

int total_victimes(stats_annee *s) {
    return s->indemnes + s->tues + s->blesses_graves + s->blesses_legers + s->non_renseignes;
}



void afficher_annee(stats_annee *s, int annee)
{
    printf("\n=== Annee %d ===\n", annee);
    if (s->accidents == 0) {
        printf("Aucun accident dans le fichier pour cette annee.\n\n");
        return;
    }
    printf("Accidents            : %d\n", s->accidents);
    printf("Victimes (total)     : %d\n", total_victimes(s));
    printf("- indemnes           : %d\n", s->indemnes);
    printf("- tues               : %d\n", s->tues);
    printf("- blesses graves     : %d\n", s->blesses_graves);
    printf("- blesses legers     : %d\n", s->blesses_legers);
    if (s->non_renseignes > 0) {
        printf("- non renseignee     : %d\n", s->non_renseignes);
    }
    printf("\n");
}

void menu_annee(stats_annee stats[])
{
    int annee;

    printf("Annees possibles : %d a %d.\n", ANNEE_MIN, ANNEE_MAX);
    while (demander_entier("Quelle annee consulter ? (0 pour quitter) : ", 0, ANNEE_MAX, &annee)
           && annee != 0) {
        if (annee < ANNEE_MIN) {
            printf("Annee hors de la periode %d a %d.\n", ANNEE_MIN, ANNEE_MAX);
        } else {
            afficher_annee(&stats[annee - ANNEE_MIN], annee);
        }
    }
    printf("Au revoir.\n");
}


int *reserver_cles(int nb_cles)
{
    int *cles = malloc(nb_cles * sizeof(int));

    if (cles == NULL && nb_cles > 0) {  
        erreur_fatale("memoire insuffisante.");
    }
    return cles;
}

int lancer_mode_annee(char *chemin)
{
    stats_annee stats[NB_ANNEES];   
    int *cles;
    int nb_cles;

    initialiser(stats);
    printf("Lecture du fichier (deux passages), patientez...\n");
    nb_cles = compter_lignes(chemin);
    cles = reserver_cles(nb_cles);
    nb_cles = lire_fichier_annee(chemin, stats, cles, nb_cles);
    compter_accidents(stats, cles, nb_cles);
    free(cles);
    menu_annee(stats);
    return 0;
}


