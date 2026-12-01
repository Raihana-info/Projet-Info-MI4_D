
#ifndef YEAR_DATA_H
#define YEAR_DATA_H

#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES 20

typedef struct{
    int accidents;
    int indemnes;
    int morts;
    int blesses_graves;
    int blesses_legers;
} StatAnnee;

void initialiser(StatAnnee tab[]);
void lire_fichier(const char *nom_fichier, StatAnnee tab[]);
void afficher(StatAnnee tab[], int annee);
void menu(StatAnnee tab[]);
void year_data(const char *nom_fichier);

#endif

