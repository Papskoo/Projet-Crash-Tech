#ifndef TYPES_H
#define TYPES_H

#define ANNEE_MIN 2005
#define ANNEE_MAX 2024
#define NB_ANNEES 20

typedef struct {
    short annee;
    int id_accident;
    char id_vehicule[16];
    char emplacement;
    char type_usager;
    char gravite;
    char genre;
    short annee_naissance;
    char trajet;
} LigneCSV;

#endif