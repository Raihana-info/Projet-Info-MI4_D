
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "year_data.h"

int main(int argc, char *argv[]){
    // Verific du nombre d'arguments
    if (argc != 3){
        printf("Erreur : il faut deux arguments.\n");
        printf("Utilisation : ./crashTech YEAR_DATA data.csv\n");
        return EXIT_FAILURE;
    }

    // Verific du mode choisi
    if (strcmp(argv[1], "YEAR_DATA") == 0){
        year_data(argv[2]);
    }
    else{
        printf("Erreur : mode non disponible.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}



























