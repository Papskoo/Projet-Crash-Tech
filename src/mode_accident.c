#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mode_accident.h"
#include "lecture_csv.h"
#include "types.h"

// 1. Liste chainee des victimes d'un vehicule
typedef struct MaillonVictime {
    short age;
    char genre;
    char type_usager;
    char gravite;
    struct MaillonVictime *suivant;
} MaillonVictime;

// 2. Liste chainee des vehicules d'un accident
typedef struct MaillonVehicule {
    char id_vehicule[16];
    char trajet;
    MaillonVictime *victimes;
    struct MaillonVehicule *suivant;
} MaillonVehicule;

// 3. Noeud de l'AVL = 1 accident
typedef struct NoeudAVL {
    long long cle; // ex: 200500000001
    MaillonVehicule *vehicules;
    int hauteur;
    struct NoeudAVL *gauche;
    struct NoeudAVL *droite;
} NoeudAVL;

// --- Fonctions utilitaires pour l'AVL ---

int max_int(int a, int b) {
    return (a > b) ? a : b;
}

int hauteur_noeud(NoeudAVL *n) {
    if (n == NULL) return 0;
    return n->hauteur;
}

int facteur_equilibre(NoeudAVL *n) {
    if (n == NULL) return 0;
    return hauteur_noeud(n->gauche) - hauteur_noeud(n->droite);
}

NoeudAVL *rotation_droite(NoeudAVL *y) {
    NoeudAVL *x = y->gauche;
    NoeudAVL *t2 = x->droite;

    x->droite = y;
    y->gauche = t2;

    y->hauteur = 1 + max_int(hauteur_noeud(y->gauche), hauteur_noeud(y->droite));
    x->hauteur = 1 + max_int(hauteur_noeud(x->gauche), hauteur_noeud(x->droite));

    return x;
}

NoeudAVL *rotation_gauche(NoeudAVL *x) {
    NoeudAVL *y = x->droite;
    NoeudAVL *t2 = y->gauche;

    y->gauche = x;
    x->droite = t2;

    x->hauteur = 1 + max_int(hauteur_noeud(x->gauche), hauteur_noeud(x->droite));
    y->hauteur = 1 + max_int(hauteur_noeud(y->gauche), hauteur_noeud(y->droite));

    return y;
}

// --- Ajout des vehicules et victimes dans un accident ---

void ajouter_donnees_accident(NoeudAVL *noeud, LigneCSV *ligne) {
    // Chercher si le vehicule existe deja dans cet accident
    MaillonVehicule *v = noeud->vehicules;
    while (v != NULL && strcmp(v->id_vehicule, ligne->id_vehicule) != 0) {
        v = v->suivant;
    }

    // S'il n'existe pas, on le cree et on l'ajoute en tete
    if (v == NULL) {
        v = malloc(sizeof(MaillonVehicule));
        if (v == NULL) {
            printf("Erreur : allocation memoire vehicule.\n");
            exit(1);
        }
        strcpy(v->id_vehicule, ligne->id_vehicule);
        v->trajet = ligne->trajet;
        v->victimes = NULL;
        v->suivant = noeud->vehicules;
        noeud->vehicules = v;
    }

    // Creer la victime et l'ajouter en tete du vehicule
    MaillonVictime *vic = malloc(sizeof(MaillonVictime));
    if (vic == NULL) {
        printf("Erreur : allocation memoire victime.\n");
        exit(1);
    }
    vic->age = (ligne->annee_naissance > 0) ? (ligne->annee - ligne->annee_naissance) : -1;
    vic->genre = ligne->genre;
    vic->type_usager = ligne->type_usager;
    vic->gravite = ligne->gravite;
    vic->suivant = v->victimes;
    v->victimes = vic;
}

// --- Insertion dans l'AVL ---

NoeudAVL *inserer_avl(NoeudAVL *noeud, long long cle, LigneCSV *ligne) {
    if (noeud == NULL) {
        NoeudAVL *nouveau = malloc(sizeof(NoeudAVL));
        if (nouveau == NULL) {
            printf("Erreur : allocation memoire AVL.\n");
            exit(1);
        }
        nouveau->cle = cle;
        nouveau->vehicules = NULL;
        nouveau->hauteur = 1;
        nouveau->gauche = NULL;
        nouveau->droite = NULL;
        ajouter_donnees_accident(nouveau, ligne);
        return nouveau;
    }

    if (cle < noeud->cle) {
        noeud->gauche = inserer_avl(noeud->gauche, cle, ligne);
    } else if (cle > noeud->cle) {
        noeud->droite = inserer_avl(noeud->droite, cle, ligne);
    } else {
        // L'accident existe deja : on ajoute juste le vehicule / la victime
        ajouter_donnees_accident(noeud, ligne);
        return noeud;
    }

    // Mise a jour de la hauteur et equilibrage
    noeud->hauteur = 1 + max_int(hauteur_noeud(noeud->gauche), hauteur_noeud(noeud->droite));
    int eq = facteur_equilibre(noeud);

    // Cas Gauche-Gauche
    if (eq > 1 && cle < noeud->gauche->cle) {
        return rotation_droite(noeud);
    }
    // Cas Droite-Droite
    if (eq < -1 && cle > noeud->droite->cle) {
        return rotation_gauche(noeud);
    }
    // Cas Gauche-Droite
    if (eq > 1 && cle > noeud->gauche->cle) {
        noeud->gauche = rotation_gauche(noeud->gauche);
        return rotation_droite(noeud);
    }
    // Cas Droite-Gauche
    if (eq < -1 && cle < noeud->droite->cle) {
        noeud->droite = rotation_droite(noeud->droite);
        return rotation_gauche(noeud);
    }

    return noeud;
}

// --- Recherche dans l'AVL ---

NoeudAVL *rechercher_avl(NoeudAVL *noeud, long long cle) {
    if (noeud == NULL || noeud->cle == cle) {
        return noeud;
    }
    if (cle < noeud->cle) {
        return rechercher_avl(noeud->gauche, cle);
    }
    return rechercher_avl(noeud->droite, cle);
}

// --- Affichage propre d'un accident ---

char *nom_trajet(char t) {
    switch (t) {
        case 1: return "Domicile - travail";
        case 2: return "Domicile - ecole";
        case 3: return "Courses";
        case 4: return "Deplacement professionnel";
        case 5: return "Loisirs";
        default: return (t >= 6) ? "Autres" : "Non renseigne";
    }
}

char *nom_gravite(char g) {
    switch (g) {
        case 1: return "Indemne";
        case 2: return "Tue";
        case 3: return "Blesse grave";
        case 4: return "Blesse leger";
        default: return "Inconnu";
    }
}

char *nom_genre(char g) {
    if (g == 1) return "Homme";
    if (g == 2) return "Femme";
    return "Inconnu";
}

char *nom_type(char t) {
    if (t == 1) return "Conducteur";
    if (t == 2) return "Passager";
    if (t == 3) return "Pieton";
    return "Inconnu";
}

void afficher_accident(NoeudAVL *acc, int annee, int id_acc) {
    printf("\n=== RECAPITULATIF ACCIDENT (%d - ID %08d) ===\n", annee, id_acc);
    MaillonVehicule *v = acc->vehicules;
    while (v != NULL) {
        printf("\n  [Vehicule %s] Trajet : %s\n", v->id_vehicule, nom_trajet(v->trajet));
        MaillonVictime *vic = v->victimes;
        while (vic != NULL) {
            printf("    - %s | %s | Age : ", nom_type(vic->type_usager), nom_genre(vic->genre));
            if (vic->age >= 0) printf("%d ans", vic->age);
            else printf("Inconnu");
            printf(" | Gravite : %s\n", nom_gravite(vic->gravite));
            vic = vic->suivant;
        }
        v = v->suivant;
    }
}

// --- Liberation memoire ---

void liberer_avl(NoeudAVL *noeud) {
    if (noeud == NULL) return;
    liberer_avl(noeud->gauche);
    liberer_avl(noeud->droite);

    MaillonVehicule *v = noeud->vehicules;
    while (v != NULL) {
        MaillonVictime *vic = v->victimes;
        while (vic != NULL) {
            MaillonVictime *tmp_vic = vic;
            vic = vic->suivant;
            free(tmp_vic);
        }
        MaillonVehicule *tmp_v = v;
        v = v->suivant;
        free(tmp_v);
    }
    free(noeud);
}

// --- Fonction principale du mode ---

void executer_mode_accident(char *nom_fichier) {
    printf("Chargement de l'AVL en cours...\n");
    FILE *fichier = ouvrir_csv(nom_fichier);
    LigneCSV ligne;
    NoeudAVL *racine = NULL;

    while (lire_ligne(fichier, &ligne) == 1) {
        long long cle = (long long)ligne.annee * 100000000LL + ligne.id_accident;
        racine = inserer_avl(racine, cle, &ligne);
    }
    fclose(fichier);
    printf("Chargement termine !\n");

    int annee = -1, id_acc = 0;
    while (1) {
        printf("\n=== RECHERCHE D'ACCIDENT (CRASH_DATA) ===\n");
        printf("Entrez l'annee de l'accident (0 pour quitter) : ");
        if (scanf("%d", &annee) != 1) {
            while (getchar() != '\n');
            printf("Entree invalide.\n");
            continue;
        }
        if (annee == 0) {
            printf("Fermeture du programme.\n");
            break;
        }

        printf("Entrez l'ID de l'accident (ex: 1 pour 00000001) : ");
        if (scanf("%d", &id_acc) != 1) {
            while (getchar() != '\n');
            printf("Entree invalide.\n");
            continue;
        }

        long long cle = (long long)annee * 100000000LL + id_acc;
        NoeudAVL *trouve = rechercher_avl(racine, cle);
        if (trouve == NULL) {
            printf("Aucun accident trouve pour l'annee %d et l'ID %d.\n", annee, id_acc);
        } else {
            afficher_accident(trouve, annee, id_acc);
        }
    }

    liberer_avl(racine);
}