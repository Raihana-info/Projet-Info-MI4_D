
#include <stdio.h>
#include <stdlib.h>
#include "year_data.h"

// Initia des statistiques a 0
void initialiser(StatAnnee tab[]){
    int i;
for (i = 0; i < NB_ANNEES; i++){
        tab[i].accidents = 0;
        tab[i].indemnes = 0;
        tab[i].morts = 0;
        tab[i].blesses_graves = 0;
        tab[i].blesses_legers = 0;
    }
}

//  comparaison pour le tri
static int comparer(const void *a, const void *b)
{
    long long x = *(const long long *)a;
    long long y = *(const long long *)b;

    if (x < y)
        return -1;

    if (x > y)
        return 1;

    return 0;
}

// Lecture du fichier et calcul des statistiques
void lire_fichier(const char *nom_fichier, StatAnnee tab[])
{
    FILE *fichier;
    char ligne[256];

    int annee, gravite, indice;
    int position, type, genre, naissance, trajet;
    int id_accident;
    char vehicule[32];

    long long *identifiants = NULL;
    long long *temp;
    size_t taille = 0;
    size_t capacite = 0;
    size_t i;

    fichier = fopen(nom_fichier, "r");

    if (fichier == NULL)
    {
        printf("Erreur : impossible d'ouvrir le fichier.\n");
        exit(EXIT_FAILURE);
    }

    // Ignorer la premiere ligne du CSV
    if (fgets(ligne, sizeof(ligne), fichier) == NULL)
    {
        printf("Erreur : fichier vide.\n");
        fclose(fichier);
        exit(EXIT_FAILURE);
    }

    // Lecture des lignes du fichier
    while (fgets(ligne, sizeof(ligne), fichier) != NULL)
    {
        if (sscanf(ligne, "%d;%d;%31[^;];%d;%d;%d;%d;%d;%d",
                   &annee, &id_accident, vehicule,
                   &position, &type, &gravite,
                   &genre, &naissance, &trajet) != 9)
        {
            printf("Erreur : ligne CSV incorrecte.\n");
            fclose(fichier);
            free(identifiants);
            exit(EXIT_FAILURE);
        }

        if (annee < ANNEE_MIN || annee > ANNEE_MAX ||
            id_accident < 0 || id_accident > 99999999)
        {
            printf("Erreur : annee ou identifiant invalide.\n");
            fclose(fichier);
            free(identifiants);
            exit(EXIT_FAILURE);
        }

        indice = annee - ANNEE_MIN;

        // Comptage des victimes selon leur gravite
        switch (gravite)
        {
            case 1:
                tab[indice].indemnes++;
                break;

            case 2:
                tab[indice].morts++;
                break;

            case 3:
                tab[indice].blesses_graves++;
                break;

            case 4:
                tab[indice].blesses_legers++;
                break;

            default:
                break;
        }

        // Agrandissement du tableau si necessaire
        if (taille == capacite)
        {
            if (capacite == 0)
                capacite = 100;
            else
                capacite = capacite * 2;

            temp = realloc(identifiants,
                           capacite * sizeof(long long));

            if (temp == NULL)
            {
                printf("Erreur : allocation impossible.\n");
                free(identifiants);
                fclose(fichier);
                exit(EXIT_FAILURE);
            }

            identifiants = temp;
        }

        // Association de l'annee et de l'identifiant
        identifiants[taille] =
            (long long)annee * 100000000LL + id_accident;

        taille++;
    }

    if (ferror(fichier))
    {
        printf("Erreur : lecture du fichier impossible.\n");
        fclose(fichier);
        free(identifiants);
        exit(EXIT_FAILURE);
    }

    fclose(fichier);

    // Tri des identifiants d'accidents
    if (taille > 1)
    {
        qsort(identifiants, taille,
              sizeof(long long), comparer);
    }

    // Comptage des accidents sans doublons
    for (i = 0; i < taille; i++)
    {
        if (i == 0 || identifiants[i] != identifiants[i - 1])
        {
            annee = identifiants[i] / 100000000LL;
            indice = annee - ANNEE_MIN;

            tab[indice].accidents++;
        }
    }

    free(identifiants);
}

// Affichage des statistiques d'une annee
void afficher(StatAnnee tab[], int annee)
{
    int indice = annee - ANNEE_MIN;

    printf("\n================================\n");
    printf("    STATISTIQUES DE %d\n", annee);
    printf("================================\n");

    printf("Nombre d'accidents : %d\n",
           tab[indice].accidents);

    printf("Personnes indemnes : %d\n",
           tab[indice].indemnes);

    printf("Nombre de morts : %d\n",
           tab[indice].morts);

    printf("Blesses graves : %d\n",
           tab[indice].blesses_graves);

    printf("Blesses legers : %d\n",
           tab[indice].blesses_legers);

    printf("================================\n");
}

// Menu de consultation
void menu(StatAnnee tab[])
{
    int choix;
    int c;

    do
    {
        printf("\n----- YEAR_DATA -----\n");
        printf("Choisir une annee entre 2005 et 2024.\n");
        printf("Entrer 0 pour quitter.\n");
        printf("Votre choix : ");

        if (scanf("%d", &choix) != 1)
        {
            if (feof(stdin))
                return;

            while ((c = getchar()) != '\n' && c != EOF)
            {
            }

            printf("Erreur : entrez un nombre.\n");
            choix = -1;
        }
        else if (choix >= ANNEE_MIN && choix <= ANNEE_MAX)
        {
            afficher(tab, choix);
        }
        else if (choix != 0)
        {
            printf("Erreur : annee invalide.\n");
        }

    } while (choix != 0);

    printf("Fin du programme.\n");
}

// Fonction principale du mode YEAR_DATA
void year_data(const char *nom_fichier)
{
    StatAnnee tab[NB_ANNEES];

    initialiser(tab);
    lire_fichier(nom_fichier, tab);
    menu(tab);
}

