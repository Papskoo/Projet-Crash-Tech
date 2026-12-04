#include <stdio.h>
#include "mode_bonus.h"
#include "lecture_csv.h"
#include "types.h"

#define NB_PLACES 10

typedef struct {
    int total;
    int tues;
    int blesses_graves;
} StatsPlace;

char *nom_place(int p) {
    switch (p) {
        case 1: return "Place 1 (Conducteur)";
        case 2: return "Place 2 (Passager avant droit - Place du mort)";
        case 3: return "Place 3 (Passager arriere droit)";
        case 4: return "Place 4 (Passager arriere gauche)";
        case 5: return "Place 5 (Passager arriere milieu)";
        case 6: return "Place 6 (Passager avant milieu)";
        case 7: return "Place 7 (Passager milieu gauche)";
        case 8: return "Place 8 (Passager milieu milieu)";
        case 9: return "Place 9 (Passager milieu droit)";
        default: return "Autre";
    }
}

void executer_mode_place_du_mort(char *nom_fichier) {
    StatsPlace stats[NB_PLACES] = {0};

    printf("Analyse des places en cours...\n");
    FILE *fichier = ouvrir_csv(nom_fichier);
    LigneCSV ligne;

    while (lire_ligne(fichier, &ligne) == 1) {
        // On garde uniquement les places 1 a 9 (dans un vehicule)
        if (ligne.emplacement >= 1 && ligne.emplacement <= 9) {
            int p = (int)ligne.emplacement;
            stats[p].total++;
            if (ligne.gravite == 2) {
                stats[p].tues++;
            } else if (ligne.gravite == 3) {
                stats[p].blesses_graves++;
            }
        }
    }
    fclose(fichier);

    printf("\n=== ANALYSE : LA PLACE DU MORT (PLACE_DU_MORT) ===\n\n");
    int pire_place = 1;
    double pire_taux = -1.0;

    for (int p = 1; p <= 9; p++) {
        if (stats[p].total > 0) {
            double taux_tues = (100.0 * stats[p].tues) / stats[p].total;
            double taux_graves = (100.0 * stats[p].blesses_graves) / stats[p].total;

            printf("%-46s | Total: %7d | Tues: %5.2f%% | Graves: %5.2f%%\n",
                   nom_place(p), stats[p].total, taux_tues, taux_graves);

            if (taux_tues > pire_taux) {
                pire_taux = taux_tues;
                pire_place = p;
            }
        }
    }

    printf("\nVerdict : la place la plus mortelle est la %s (%.2f%% de tues).\n",
           nom_place(pire_place), pire_taux);
}