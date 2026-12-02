#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lecture_csv.h"

FILE *ouvrir_csv(char *nom_fichier) {
    FILE *fichier = fopen(nom_fichier, "r");
    if (fichier == NULL) {
        printf("Erreur : impossible d'ouvrir le fichier %s\n", nom_fichier);
        exit(1);
    }

    // On saute la premiere ligne (les titres des colonnes)
    char texte[256];
    if (fgets(texte, 256, fichier) == NULL) {
        printf("Erreur : le fichier est vide\n");
        fclose(fichier);
        exit(1);
    }

    return fichier;
}

int lire_ligne(FILE *fichier, LigneCSV *ligne) {
    char texte[256];
    int annee, id_acc, emp, type, grav, genre, naissance, trajet;
    char vehicule[16];

    while (fgets(texte, 256, fichier) != NULL) {
        int nb = sscanf(texte, "%d;%d;%15[^;];%d;%d;%d;%d;%d;%d",
                        &annee, &id_acc, vehicule, &emp, &type,
                        &grav, &genre, &naissance, &trajet);

        if (nb == 9) {
            ligne->annee = (short)annee;
            ligne->id_accident = id_acc;
            strcpy(ligne->id_vehicule, vehicule);
            ligne->emplacement = (char)emp;
            ligne->type_usager = (char)type;
            ligne->gravite = (char)grav;
            ligne->genre = (char)genre;
            ligne->annee_naissance = (short)naissance;
            ligne->trajet = (char)trajet;
            return 1;
        }
    }

    return 0; // Fin du fichier
}