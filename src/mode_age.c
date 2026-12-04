#include <stdio.h>
#include <stdlib.h>
#include "mode_age.h"
#include "lecture_csv.h"
#include "types.h"

// Un maillon de la liste chainee = un age
typedef struct MaillonAge {
    short age;
    // compteurs[genre][type_usager]
    // genre : 1 = Homme, 2 = Femme
    // type_usager : 1 = Conducteur, 2 = Passager, 3 = Pieton
    int compteurs[3][4];
    struct MaillonAge *suivant;
} MaillonAge;

// Cree un nouveau maillon initialise a 0
MaillonAge *creer_maillon(short age) {
    MaillonAge *nouveau = malloc(sizeof(MaillonAge));
    if (nouveau == NULL) {
        printf("Erreur : probleme d'allocation memoire.\n");
        exit(1);
    }
    nouveau->age = age;
    for (int g = 0; g < 3; g++) {
        for (int t = 0; t < 4; t++) {
            nouveau->compteurs[g][t] = 0;
        }
    }
    nouveau->suivant = NULL;
    return nouveau;
}

// Ajoute une victime dans la liste chainee (triee par age croissant)
MaillonAge *ajouter_victime(MaillonAge *tete, short age, char genre, char type) {
    if (genre < 1 || genre > 2 || type < 1 || type > 3) {
        return tete;
    }

    // Cas 1 : la liste est vide ou l'age doit aller en tete
    if (tete == NULL || age < tete->age) {
        MaillonAge *nouveau = creer_maillon(age);
        nouveau->compteurs[(int)genre][(int)type]++;
        nouveau->suivant = tete;
        return nouveau;
    }

    // Cas 2 : on parcourt la liste pour trouver l'age ou sa place
    MaillonAge *courant = tete;
    while (courant->suivant != NULL && courant->suivant->age <= age) {
        courant = courant->suivant;
    }

    if (courant->age == age) {
        courant->compteurs[(int)genre][(int)type]++;
    } else {
        MaillonAge *nouveau = creer_maillon(age);
        nouveau->compteurs[(int)genre][(int)type]++;
        nouveau->suivant = courant->suivant;
        courant->suivant = nouveau;
    }

    return tete;
}

// Libere toute la memoire de la liste chainee
void liberer_liste(MaillonAge *tete) {
    MaillonAge *courant = tete;
    while (courant != NULL) {
        MaillonAge *a_supprimer = courant;
        courant = courant->suivant;
        free(a_supprimer);
    }
}

// Affiche une petite barre visuelle proportionnelle au pourcentage
void afficher_barre(double pourcentage) {
    int nb_etoiles = (int)(pourcentage / 2.0); // 1 '#' pour 2%
    for (int i = 0; i < nb_etoiles; i++) {
        printf("#");
    }
}

// Affiche la pyramide des ages selon les filtres choisis
// filtre_genre : 0 = Tous, 1 = Hommes, 2 = Femmes
// filtre_type  : 0 = Tous, 1 = Conducteurs, 2 = Passagers, 3 = Pietons
void afficher_pyramide(MaillonAge *tete, int filtre_genre, int filtre_type) {
    // 1. Calculer le total pour les pourcentages
    long total = 0;
    MaillonAge *courant = tete;
    while (courant != NULL) {
        for (int g = 1; g <= 2; g++) {
            if (filtre_genre != 0 && g != filtre_genre) continue;
            for (int t = 1; t <= 3; t++) {
                if (filtre_type != 0 && t != filtre_type) continue;
                total += courant->compteurs[g][t];
            }
        }
        courant = courant->suivant;
    }

    if (total == 0) {
        printf("\nAucune donnee ne correspond a ces filtres.\n");
        return;
    }

    // 2. Afficher chaque age avec son pourcentage et sa barre
    printf("\n--- PYRAMIDE DES AGES (Total : %ld victimes) ---\n", total);
    courant = tete;
    while (courant != NULL) {
        int nb_age = 0;
        for (int g = 1; g <= 2; g++) {
            if (filtre_genre != 0 && g != filtre_genre) continue;
            for (int t = 1; t <= 3; t++) {
                if (filtre_type != 0 && t != filtre_type) continue;
                nb_age += courant->compteurs[g][t];
            }
        }

        if (nb_age > 0) {
            double pct = (100.0 * nb_age) / total;
            printf("%3d ans | %6.2f%% (%6d) | ", courant->age, pct, nb_age);
            afficher_barre(pct);
            printf("\n");
        }
        courant = courant->suivant;
    }
}

void executer_mode_age(char *nom_fichier) {
    printf("Chargement des donnees en cours...\n");
    FILE *fichier = ouvrir_csv(nom_fichier);
    LigneCSV ligne;
    MaillonAge *liste_ages = NULL;

    while (lire_ligne(fichier, &ligne) == 1) {
        if (ligne.annee_naissance > 0) {
            short age = ligne.annee - ligne.annee_naissance;
            if (age >= 0 && age <= 120) {
                liste_ages = ajouter_victime(liste_ages, age, ligne.genre, ligne.type_usager);
            }
        }
    }
    fclose(fichier);

    // Menu interactif
    int choix = -1;
    while (choix != 0) {
        printf("\n=== STATISTIQUES PAR AGE (AGE_DATA) ===\n");
        printf("1. Consulter par type de personne (avec filtre genre optionnel)\n");
        printf("2. Consulter par genre (avec filtre type optionnel)\n");
        printf("0. Quitter\n");
        printf("Votre choix : ");

        if (scanf("%d", &choix) != 1) {
            while (getchar() != '\n');
            printf("Entree invalide.\n");
            continue;
        }

        if (choix == 1) {
            int type = 0, genre = 0;
            printf("Type (0=Tous, 1=Conducteur, 2=Passager, 3=Pieton) : ");
            if (scanf("%d", &type) != 1) {
                while (getchar() != '\n');
                type = 0;
            }
            printf("Filtre genre (0=Tous, 1=Homme, 2=Femme) : ");
            if (scanf("%d", &genre) != 1) {
                while (getchar() != '\n');
                genre = 0;
            }
            afficher_pyramide(liste_ages, genre, type);
        } else if (choix == 2) {
            int genre = 0, type = 0;
            printf("Genre (0=Tous, 1=Homme, 2=Femme) : ");
            if (scanf("%d", &genre) != 1) {
                while (getchar() != '\n');
                genre = 0;
            }
            printf("Filtre type (0=Tous, 1=Conducteur, 2=Passager, 3=Pieton) : ");
            if (scanf("%d", &type) != 1) {
                while (getchar() != '\n');
                type = 0;
            }
            afficher_pyramide(liste_ages, genre, type);
        } else if (choix == 0) {
            printf("Fermeture du programme.\n");
        } else {
            printf("Choix inconnu.\n");
        }
    }

    liberer_liste(liste_ages);
}