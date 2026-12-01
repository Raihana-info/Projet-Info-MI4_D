#ifndef YEAR_DATA_H
#define YEAR_DATA_H

typedef struct
{
    int accidents;
    int indemnes;
    int morts;
    int blesses_graves;
    int blesses_legers;
} StatAnnee;

void year_data(const char *nom_fichier);

#endif
