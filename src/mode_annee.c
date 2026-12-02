#include <stdio.h>
#include <stdlib.h>
#include "mode_annee.h"
#include "lecture_csv.h"
#include "types.h"

#define MAX_ID_ACCIDENT 200000

typedef struct {
    int nb_accidents;
    int nb_indemnes;
    int nb_tues;
    int nb_blesses_graves;
    int nb_blesses_legers;
} StatsAnnee;

void executer_mode_annee(char *nom_fichier) {
    // 1. Tableau statique pour les 20 annees (2005 a 2024), initialise a 0
    StatsAnnee stats[NB_ANNEES] = {0};

    // Tableau temporaire pour ne pas compter 2 fois le meme accident (meme si le fichier est melange)
    char *deja_vu[NB_ANNEES];
    for (int i = 0; i < NB_ANNEES; i++) {
        deja_vu[i] = calloc(MAX_ID_ACCIDENT, sizeof(char));
        if (deja_vu[i] == NULL) {
            printf("Erreur : probleme d'allocation memoire.\n");
            exit(1);
        }
    }

    // 2. Lecture du fichier CSV
    printf("Chargement des donnees en cours...\n");
    FILE *fichier = ouvrir_csv(nom_fichier);
    LigneCSV ligne;

    while (lire_ligne(fichier, &ligne) == 1) {
        if (ligne.annee < ANNEE_MIN || ligne.annee > ANNEE_MAX) {
            continue;
        }

        int i = ligne.annee - ANNEE_MIN;

        // Compter l'accident une seule fois
        if (ligne.id_accident >= 0 && ligne.id_accident < MAX_ID_ACCIDENT) {
            if (deja_vu[i][ligne.id_accident] == 0) {
                deja_vu[i][ligne.id_accident] = 1;
                stats[i].nb_accidents++;
            }
        }

        // Compter la gravite de la victime
        if (ligne.gravite == 1) {
            stats[i].nb_indemnes++;
        } else if (ligne.gravite == 2) {
            stats[i].nb_tues++;
        } else if (ligne.gravite == 3) {
            stats[i].nb_blesses_graves++;
        } else if (ligne.gravite == 4) {
            stats[i].nb_blesses_legers++;
        }
    }

    fclose(fichier);

    // On libere le tableau temporaire des qu'on n'en a plus besoin
    for (int i = 0; i < NB_ANNEES; i++) {
        free(deja_vu[i]);
    }

    // 3. Menu interactif en boucle
    int choix = -1;
    while (choix != 0) {
        printf("\n=== STATISTIQUES PAR ANNEE (YEAR_DATA) ===\n");
        printf("Entrez une annee entre %d et %d (0 pour quitter) : ", ANNEE_MIN, ANNEE_MAX);

        if (scanf("%d", &choix) != 1) {
            // Si l'utilisateur tape des lettres au lieu d'un nombre
            while (getchar() != '\n');
            printf("Entree invalide, veuillez saisir un nombre.\n");
            continue;
        }

        if (choix == 0) {
            printf("Fermeture du programme.\n");
        } else if (choix >= ANNEE_MIN && choix <= ANNEE_MAX) {
            int i = choix - ANNEE_MIN;
            printf("\n--- Annee %d ---\n", choix);
            printf("Nombre total d'accidents : %d\n", stats[i].nb_accidents);
            printf("Indemnes                 : %d\n", stats[i].nb_indemnes);
            printf("Tues                     : %d\n", stats[i].nb_tues);
            printf("Blesses graves           : %d\n", stats[i].nb_blesses_graves);
            printf("Blesses legers           : %d\n", stats[i].nb_blesses_legers);
        } else {
            printf("Annee hors limite (%d a %d).\n", ANNEE_MIN, ANNEE_MAX);
        }
    }
}