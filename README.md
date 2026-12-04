# Projet Crash-Tech

Projet d'algorithmique et de programmation en C dans le cadre du cours d'informatique 3 à CY Tech en Pré-Ing-2.  
L'application permet d'analyser un paquet de données massif (~90 Mo, plus d'1,28 million d'accidents de la route de 2005 à 2024) en optimisant l'empreinte mémoire et le temps d'exécution grâce à l'allocation dynamique environ 56 allocs pour 56 frees.

## Équipe
* Chady Mortady
* Zajacrue-hue Hugo
* Baccouche Fadi

---

## Architecture du projet

// text
Projet-Crash-Tech/
├── include/
│   ├── types.h          # Structures de données optimisées (short, char, int)
│   ├── lecture_csv.h    # Prototypes du lecteur CSV
│   ├── mode_annee.h     # Mode YEAR_DATA
│   ├── mode_age.h       # Mode AGE_DATA
│   ├── mode_accident.h  # Mode CRASH_DATA
│   └── mode_bonus.h     # Mode bonus PLACE_DU_MORT
├── src/
│   ├── main.c           # Point d'entrée et gestion des arguments
│   ├── lecture_csv.c    # Lecture rapide du CSV et saut d'en-tête
│   ├── mode_annee.c     # Tableau statique (20 années)
│   ├── mode_age.c       # Liste chaînée triée par âge
│   ├── mode_accident.c  # Arbre AVL d'accidents + listes chaînées imbriquées
│   └── mode_bonus.c     # Analyse de mortalité par place dans le véhicule
├── donnees/             # Dossier local pour les fichiers CSV (ignoré par Git)
├── Makefile             # Compilation automatisée
└── README.md