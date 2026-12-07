
#include <stdio.h>
#include <string.h>
#include "lecteur_csv.h"
#include "utilitaires.h"

#define TAILLE_LIGNE 256    
// une ligne correcte fait environ 35 caractères 
#define NB_SEPARATEURS 8     
// 9 colonnes = 8 ';' 
#define EMPLACEMENT_MAX 99   
// au-delà, l'emplacement est considere inconnu 

// En-tete impose par le format du fichier (il est en anglais dans les donnees) 
#define ENTETE_ATTENDU "year;collision_id;vehicle_id;location;user_type;severity;gender;birth_year;purpose"

// Arrete le programme avec un message qui donne le numero de la ligne fautive 
void erreur_ligne(const lecteur_csv *lecteur, const char *message)
{
    fprintf(stderr, "[ligne %lu] ", lecteur->numero_ligne);
    erreur_fatale(message);
}

// Lit une ligne dans la saisie (de taille TAILLE_LIGNE).
// Renvoie 1 si une ligne a ete lue, 0 à la fin du fichier. 
int lire_ligne_brute(lecteur_csv *lecteur, char *saisie)
{
    if (fgets(saisie, TAILLE_LIGNE, lecteur->fichier) == NULL) {
        return 0;
    }
    lecteur->numero_ligne++;
    // pas de '\n' et pas à la fin du fichier : la ligne ne tenait pas dans le saisie 
    if (strlen(saisie) == TAILLE_LIGNE - 1 && saisie[TAILLE_LIGNE - 2] != '\n') {
        erreur_ligne(lecteur, "ligne trop longue.");
    }
    return 1;
}

// Supprime les caractères de fin de ligne ('\n' et le '\r' des fichiers Windows) 
void supprimer_fin_ligne(char *saisie)
{
    int longueur = strlen(saisie);
    while (longueur > 0 && (saisie[longueur - 1] == '\n' || saisie[longueur - 1] == '\r')) {
        saisie[longueur - 1] = '\0';
        longueur--;
    }
}

// Remplace chaque ';' par un espace pour que sscanf puisse lire les champs.
// Renvoie le nombre de ';' trouves. 
int remplacer_separateurs(char *saisie)
{
    int nombre = 0;
    int i;
    for (i = 0; saisie[i] != '\0'; i++) {
        if (saisie[i] == ';') {
            saisie[i] = ' ';
            nombre++;
        }
    }
    return nombre;
}

// Ouvre le fichier et verifie son en-tete ; arret avec un message si c'est impossible 
lecteur_csv csv_ouvrir(const char *chemin)
{
    char saisie[TAILLE_LIGNE];
    lecteur_csv lecteur;

    lecteur.fichier = fopen(chemin, "r");
    lecteur.numero_ligne = 0;
    if (lecteur.fichier == NULL) {
        fprintf(stderr, "Fichier : %s\n", chemin);
        erreur_fatale("impossible d'ouvrir le fichier de donnees.");
    }
    if (lire_ligne_brute(&lecteur, saisie) == 0) {
        erreur_fatale("le fichier de donnees est vide.");
    }
    supprimer_fin_ligne(saisie);
    if (strcmp(saisie, ENTETE_ATTENDU) != 0) {
        erreur_ligne(&lecteur, "en-tete incorrect, ce n'est pas un fichier Crash Tech.");
    }
    return lecteur;
}

// Renvoie valeur si elle est comprise entre 0 et max - 1, sinon 0 (= inconnu).
// Cela garantit que la valeur peut servir d'indice dans un tableau. */
int valeur_ou_inconnu(int valeur, int max)
{
    if (valeur < 0 || valeur >= max) {
        return 0;
    }
    return valeur;
}

// Recopie les valeurs lues dans la ligne (l'annee et le numero sont deja verifies).
// Les valeurs hors des codes du sujet sont remplacees par 0 (= inconnu). */
void remplir_ligne(ligne_csv *ligne, int annee, int id, int emplacement, int type_usager, int gravite, int genre, int annee_naissance)
{
    ligne->annee = annee;
    ligne->id_collision = id;
    ligne->emplacement = valeur_ou_inconnu(emplacement, EMPLACEMENT_MAX + 1);
    ligne->type_usager = valeur_ou_inconnu(type_usager, NB_TYPES_USAGER);
    ligne->gravite = valeur_ou_inconnu(gravite, NB_GRAVITES);
    ligne->genre = valeur_ou_inconnu(genre, NB_GENRES);
    //Une naissance après l'accident est impossible : inconnue 
    ligne->annee_naissance = valeur_ou_inconnu(annee_naissance, annee + 1);
}

int csv_lire_ligne(lecteur_csv *lecteur, ligne_csv *ligne)
{
    char saisie[TAILLE_LIGNE];
    char en_trop;
    int annee, id, emplacement, type_usager, gravite, genre, annee_naissance;

    do {
        if (lire_ligne_brute(lecteur, saisie) == 0) {
            return 0;
        }
        supprimer_fin_ligne(saisie);
    } while (saisie[0] == '\0');   /* les lignes vides sont ignorees */

    if (remplacer_separateurs(saisie) != NB_SEPARATEURS) {
        erreur_ligne(lecteur, "ligne mal formee (9 colonnes separees par ';' attendues).");
    }
    // 9 champs attendus ; %c ne doit rien trouver après le dernier champ.
     // %9d limite chaque nombre à 9 chiffres : un nombre plus grand que int est un comportement
     // indefini en C. Un nombre trop long est donc coupe en deux, ce qui fait un champ en trop
     // et declenche l'erreur. 
    if (sscanf(saisie, "%9d %9d %3s %9d %9d %9d %9d %9d %9d %c", &annee, &id, ligne->id_vehicule,
               &emplacement, &type_usager, &gravite, &genre, &annee_naissance,
               &ligne->trajet, &en_trop) != 9) {
        erreur_ligne(lecteur, "ligne mal formee (champ vide, trop long ou non numerique).");
    }
    if (annee < ANNEE_MIN || annee > ANNEE_MAX) {
        erreur_ligne(lecteur, "annee en dehors de la periode 2005-2024.");
    }
    if (id < 0 || id > ID_MAX) {
        erreur_ligne(lecteur, "collision_id invalide (entre 0 et 99999999).");
    }
    remplir_ligne(ligne, annee, id, emplacement, type_usager, gravite, genre, annee_naissance);
    return 1;
}

int age_victime(const ligne_csv *ligne){
    int age;
    if (ligne->annee_naissance == 0) {
        return -1;
    }
    age = ligne->annee - ligne->annee_naissance;
    if (age > AGE_MAX) {
        return -1;
    }
    return age;
}
