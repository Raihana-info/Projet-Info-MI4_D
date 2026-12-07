
 // mode_annee.c
 // Mode YEAR_DATA : statistiques d'accidents par annee.
 
 // Structure : un tableau de NB_ANNEES cases, une par annee (2005 à 2024).
 
 // Une ligne du fichier = une victime. Un accident a donc plusieurs lignes, et
  //elles ne sont pas forcement côte à côte (fichiers "shuffled"). Pour compter
  //chaque accident une seule fois :
  //  1. pendant la lecture, on range la cle (annee + numero) de chaque ligne
    //   dans un tableau dynamique, et on compte les victimes par gravite ;
    //2. on trie ce tableau : les lignes d'un même accident deviennent voisines ;
   //3. on parcourt le tableau trie : on compte un accident à chaque
     //  changement de cle.
  //Le fichier n'est lu qu'une seule fois.

#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"
#include "lecteur_csv.h"
#include "utilitaires.h"

#define COEF_ANNEE (ID_MAX + 1)    
   // 100 000 000 : decale l'annee au-dessus du numero pour la clé (par exemple : 10000001)
#define CAPACITE_DEPART 1000       
   // taille initiale du tableau des cles 

// Met toutes les cases du tableau à zero 
void initialiser(stats_annee stats[])
{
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

// Comparaison de deux cles, pour qsort 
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

// Ajoute une victime au compteur de sa gravite 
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

// Premiere lecture : compte les lignes de donnees du fichier (une ligne = une victime) 
unsigned int compter_lignes(const char *chemin)
{
    lecteur_csv lecteur = csv_ouvrir(chemin);
    ligne_csv ligne;
    unsigned int nb_lignes = 0;

    while (csv_lire_ligne(&lecteur, &ligne)) {
        nb_lignes++;
    }
    fclose(lecteur.fichier);
    return nb_lignes;
}

// Deuxieme lecture : compte les victimes par gravite et range la cle de chaque ligne dans cles[].
// cles[] a nb_cles cases : on s'arrete si elles sont toutes remplies.
// Renvoie le nombre de cles rangees. 

unsigned int lire_fichier_annee(const char *chemin, stats_annee stats[], unsigned int cles[], unsigned int nb_cles) {
    lecteur_csv lecteur = csv_ouvrir(chemin);
    ligne_csv ligne;
    unsigned int taille = 0;

    while (taille < nb_cles && csv_lire_ligne(&lecteur, &ligne)) {
        compter_victime(&stats[ligne.annee - ANNEE_MIN], ligne.gravite);
        cles[taille] = (unsigned int)(ligne.annee - ANNEE_MIN) * COEF_ANNEE + ligne.id_collision;
        taille++;
    }
    fclose(lecteur.fichier);
    return taille;
}

// Trie les cles puis compte un accident à chaque changement de cle 
void compter_accidents(stats_annee stats[], unsigned int cles[], unsigned int nb_cles){
    unsigned int i;

    if (nb_cles > 1) {
        qsort(cles, nb_cles, sizeof(unsigned int), comparer);
    }
    for (i = 0; i < nb_cles; i++) {
        if (i == 0 || cles[i] != cles[i - 1]) {
            stats[cles[i] / COEF_ANNEE].accidents++;
        }
    }
}

// Total des victimes d'une annee 
unsigned int total_victimes(const stats_annee *s)
{
    return s->indemnes + s->tues + s->blesses_graves + s->blesses_legers + s->non_renseignes;
}


// Affiche les statistiques d'une annee 
void afficher_annee(const stats_annee *s, int annee)
{
    printf("\n=== Annee %d ===\n", annee);
    if (s->accidents == 0) {
        printf("Aucun accident dans le fichier pour cette annee.\n\n");
        return;
    }
    printf("Accidents            : %u\n", s->accidents);
    printf("Victimes (total)     : %u\n", total_victimes(s));
    printf("- indemnes           : %u\n", s->indemnes);
    printf("- tues               : %u\n", s->tues);
    printf("- blesses graves     : %u\n", s->blesses_graves);
    printf("- blesses legers     : %u\n", s->blesses_legers);
    if (s->non_renseignes > 0) {
        printf("- non renseignee     : %u\n", s->non_renseignes);
    }
    printf("\n");
}

// Menu : l'utilisateur consulte autant d'annees qu'il veut, 0 pour quitter 
void menu_annee(const stats_annee stats[]) {
    int annee;

    printf("Annees possibles : %d a %d.\n", ANNEE_MIN, ANNEE_MAX);
    while (demander_entier("Quelle annee consultee ? (0 pour quitter) : ", 0, ANNEE_MAX, &annee) && annee != 0) {
        if (annee < ANNEE_MIN) {
            printf("Annee hors de la periode %d a %d.\n", ANNEE_MIN, ANNEE_MAX);
        } 
        else afficher_annee(&stats[annee - ANNEE_MIN], annee);
    }
    printf("Au revoir.\n");
    
}

// Reserve le tableau des cles (nb_cles cases) ; arret si la memoire manque 
unsigned int *reserver_cles(unsigned int nb_cles)
{
    unsigned int *cles = malloc(nb_cles * sizeof(unsigned int));

    if (cles == NULL && nb_cles > 0) {   // malloc(0) peut renvoyer NULL sans que ce soit une erreur 
        erreur_fatale("memoire insuffisante.");
    }
    return cles;
}

int lancer_mode_annee(const char *chemin)
{
    stats_annee stats[NB_ANNEES];   // le tableau statique du sujet : une case par annee 
    unsigned int *cles;
    unsigned int nb_cles;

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





//voir avec ella 


/*
// Met toutes les cases du tableau à zero 
static void initialiser(stats_annee_t stats[]) {
    int i, g;
    for (i = 0; i < NB_ANNEES; i++) {
        stats[i].accidents = 0;
        stats[i].id_max = 0;
        stats[i].vu = NULL;
        for (g = 0; g < NB_GRAVITES; g++) {
            stats[i].victimes[g] = 0;
        }
    }
}

//Première lecture : cherche le plus grand numero d'accident de chaque annee.
// L'annee d'une ligne est toujours entre ANNEE_MIN et ANNEE_MAX (verifie par le lecteur). 
static void chercher_id_max(const char *chemin, stats_annee_t stats[]) {
    FILE *fichier = csv_ouvrir(chemin);
    ligne_csv_t ligne;
    stats_annee_t *s;

    while (csv_lire_ligne(fichier, &ligne)) {
        s = &stats[ligne.annee - ANNEE_MIN];
        if (ligne.id_collision > s->id_max) {
            s->id_max = ligne.id_collision;
        }
    }
    fclose(fichier);
}

// Cree le tableau "vu" de chaque annee, rempli de 0 (calloc) 
static void reserver_vu(stats_annee_t stats[]) {
    int i;
    for (i = 0; i < NB_ANNEES; i++) {
        stats[i].vu = calloc(stats[i].id_max + 1, sizeof(unsigned char));
        if (stats[i].vu == NULL) {
            erreur_fatale("memoire insuffisante.");
        }
    }
}

// Deuxième lecture : compte les accidents (une seule fois chacun) et les victimes 
static void compter(const char *chemin, stats_annee_t stats[]) {
    FILE *fichier = csv_ouvrir(chemin);
    ligne_csv_t ligne;
    stats_annee_t *s;

    while (csv_lire_ligne(fichier, &ligne)) {
        s = &stats[ligne.annee - ANNEE_MIN];
        if (ligne.id_collision > s->id_max) {
            erreur_fatale("le fichier a change pendant la lecture.");
        }
        if (s->vu[ligne.id_collision] == 0) {
            s->vu[ligne.id_collision] = 1;
            s->accidents++;
        }
        s->victimes[ligne.gravite]++;
    }
    fclose(fichier);
}

// Libère les tableaux "vu" : ils ne servent plus une fois le comptage fini 
static void liberer_vu(stats_annee_t stats[]) {
    int i;
    for (i = 0; i < NB_ANNEES; i++) {
        free(stats[i].vu);
        stats[i].vu = NULL;
    }
}

// Affiche le total du fichier, pour verifier que la lecture est complète 
static void afficher_resume(const stats_annee_t stats[]) {
    unsigned int accidents = 0, victimes = 0;
    int i, g;

    for (i = 0; i < NB_ANNEES; i++) {
        accidents += stats[i].accidents;
        for (g = 0; g < NB_GRAVITES; g++) {
            victimes += stats[i].victimes[g];
        }
    }
    printf("Fichier lu : %u accidents, %u victimes.\n", accidents, victimes);
}

// Affiche les statistiques d'une annee 
static void afficher_annee(const stats_annee_t *s, int annee) {
    unsigned int total = 0;
    int g;

    for (g = 0; g < NB_GRAVITES; g++) {
        total += s->victimes[g];
    }
    printf("\n=== Annee %d ===\n", annee);
    if (s->accidents == 0) {
        printf("Aucun accident dans le fichier pour cette annee.\n\n");
        return;
    }
    printf("Accidents            : %u\n", s->accidents);
    printf("Victimes (total)     : %u\n", total);
    printf("  indemnes           : %u\n", s->victimes[1]);
    printf("  tues               : %u\n", s->victimes[2]);
    printf("  blesses graves     : %u\n", s->victimes[3]);
    printf("  blesses legers     : %u\n", s->victimes[4]);
    if (s->victimes[0] > 0) {
        printf("  non renseignee     : %u\n", s->victimes[0]);
    }
    printf("\n");
}

// Menu : l'utilisateur consulte autant d'annees qu'il veut, 0 pour quitter 
static void menu(const stats_annee_t stats[]) {
    int annee;

    printf("Annees possibles : %d à %d.\n", ANNEE_MIN, ANNEE_MAX);
    while (demander_entier("Quelle annee consulter ? (0 pour quitter) : ", 0, ANNEE_MAX, &annee)
           && annee != 0) {
        if (annee < ANNEE_MIN) {
            printf("Annee hors de la periode %d à %d.\n", ANNEE_MIN, ANNEE_MAX);
        } else {
            afficher_annee(&stats[annee - ANNEE_MIN], annee);
        }
    }
    printf("Au revoir.\n");
}

int lancer_mode_annee(const char *chemin) {
    stats_annee_t stats[NB_ANNEES];   // le tableau statique du sujet : une case par annee 

    initialiser(stats);
    printf("Lecture du fichier (deux passages), patientez...\n");
    chercher_id_max(chemin, stats);
    reserver_vu(stats);
    compter(chemin, stats);
    liberer_vu(stats);
    afficher_resume(stats);
    menu(stats);
    return 0;
}
*/
