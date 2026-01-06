# Arena de Défis Algorithmiques

## Description
Arena de Défis Algorithmiques est un projet éducatif conçu pour offrir une série de mini-jeux algorithmiques. Chaque défi met en avant des concepts de programmation et de résolution de problèmes. Ce projet est idéal pour les étudiants et les passionnés d'algorithmes souhaitant s'entraîner tout en s'amusant.

## Fonctionnalités
- **Compte Bon** : Résolvez des équations mathématiques pour atteindre un nombre cible en utilisant des opérations comme l'addition, la soustraction, la multiplication et la division.
- **Mastermind** : Devinez un code secret en un nombre limité de tentatives en recevant des indices sur les chiffres corrects et leurs positions.
- **Robot Pathfinding** : Trouvez le chemin optimal pour un robot dans une grille en évitant les obstacles.
- **Sorting Challenge** : Réorganisez un tableau dans le bon ordre en effectuant des échanges limités.
- **Labyrinthe** : Résolvez un labyrinthe généré aléatoirement en déplaçant un joueur du point de départ à l'objectif.

## Structure du Projet
```mermaid
graph TD
    A[Projet Arena de Défis Algorithmiques]
    A --> B[challenges/]
    A --> C[include/]
    A --> D[src/]
    A --> E[data/]
    A --> F[build/]

    B --> B1[compte_bon.c]
    B --> B2[mastermind.c]
    B --> B3[robot.c]
    B --> B4[sorting.c]
    B --> B5[maze.c]

    C --> C1[common.h]
    C --> C2[ui.h]
    C --> C3[compte_bon.h]
    C --> C4[mastermind.h]
    C --> C5[robot.h]
    C --> C6[sorting.h]
    C --> C7[maze.h]

    D --> D1[main.c]
    D --> D2[common.c]
    D --> D3[ui.c]

    E --> E1[leaderboard.txt]

    F[Répertoire de compilation]
```

## Compilation
### Windows
Exécutez le script `build.bat` :
```bash
build.bat
```

### Linux/MacOS
Exécutez le script `build.sh` :
```bash
./build.sh
```

### Avec Makefile
Utilisez la commande suivante :
```bash
make
```

## Utilisation
1. Lancez l'application compilée `Arena.exe`.
2. Naviguez dans le menu pour choisir un défi.
3. Résolvez les défis et essayez d'obtenir le meilleur score !

## Auteur
Ce projet a été réalisé par un étudiant passionné d'algorithmes et de programmation. Merci à ma professeure pour son soutien et son intérêt pour ce projet.

## Licence
Ce projet est sous licence libre. Vous pouvez l'utiliser et le modifier à des fins éducatives.