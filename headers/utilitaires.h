
 // utilitaires.h
 // Petits outils communs à tous les modules.
 
#ifndef UTILITAIRES_H
#define UTILITAIRES_H

// Affiche "Erreur : <message>" sur la sortie d'erreur et arrête le programme 
void erreur_fatale(const char *message);

// Pose la question et lit un nombre entier au clavier, compris entre min et max.
//Redemande tant que la saisie est invalide.
// Renvoie 1 et met le nombre dans *valeur si la saisie est correcte.
//Renvoie 0 si la saisie est terminée (Ctrl-D) : il n'y a plus rien à lire. 

int demander_entier(const char *question, int min, int max, int *valeur);

#endif
