#ifndef LECTURE_CSV_H
#define LECTURE_CSV_H

#include <stdio.h>
#include "types.h"

FILE *ouvrir_csv(char *nom_fichier);
int lire_ligne(FILE *fichier, LigneCSV *ligne);

#endif