#include <stdio.h>
#include <string.h>
#include "mode_annee.h"
#include "mode_age.h"
#include "mode_accident.h"
#include "mode_bonus.h"

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Erreur : il faut 2 arguments.\n");
        printf("Usage : %s <MODE> <fichier.csv>\n", argv[0]);
        return 1;
    }

    char *mode = argv[1];
    char *fichier = argv[2];

    if (strcmp(mode, "YEAR_DATA") == 0) {
        executer_mode_annee(fichier);
    } else if (strcmp(mode, "AGE_DATA") == 0) {
        executer_mode_age(fichier);
    } else if (strcmp(mode, "CRASH_DATA") == 0) {
        executer_mode_accident(fichier);
    }
      else if (strcmp(mode, "PLACE_DU_MORT") == 0) {
        executer_mode_place_du_mort(fichier);
    } else {
        printf("Erreur : mode '%s' inconnu.\n", mode);
        return 1;
    }

    return 0;
}