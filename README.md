# Jeu de la vie

Automate cellulaire de Conway en C++, avec un mode console et un mode graphique.
Projet de POO, 2e année.

## Compilation

Il faut g++, make et SFML 3.

```bash
sudo apt-get install g++ make libsfml-dev
make         # construit ./jeu_de_la_vie
make test    # lance les tests unitaires
make clean   # supprime les programmes compilés
```

Les tests n'utilisent pas SFML : `make test` fonctionne même sans elle.

## Lancer le programme

```bash
./jeu_de_la_vie exemples/planeur.txt                       # mode console
./jeu_de_la_vie exemples/planeur.txt --iterations 20
./jeu_de_la_vie exemples/clignotant.txt --graphique --delai 300
```

En **mode console**, chaque itération est écrite dans un fichier du dossier
`<nom_du_fichier>_out`, à côté du fichier d'entrée.

En **mode graphique**, une fenêtre s'ouvre :

| Touche | Effet |
|---|---|
| Haut | plus rapide |
| Bas | plus lent |
| Espace | pause |
| Échap | quitter |

La simulation s'arrête quand la grille n'évolue plus, ou au nombre maximal
d'itérations (100 par défaut).

## Format des fichiers de grille

La première ligne donne le nombre de lignes et de colonnes. Ensuite vient la
matrice : `1` pour une cellule vivante, `0` pour une cellule morte.

```
5 10
0 0 1 0 0 0 0 0 0 0
0 0 0 1 0 0 0 0 0 0
0 1 1 1 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
0 0 0 0 0 0 0 0 0 0
```

Trois exemples sont fournis dans `exemples/` : un planeur, un clignotant et un bloc.

Les bords de la grille sont fermés : une cellule du bord a moins de voisines.

## Vérifier un résultat

```bash
./jeu_de_la_vie depart.txt --verifier attendu.txt --iterations 4
```

Le programme renvoie 0 si la grille obtenue est conforme, 1 sinon, 2 en cas d'erreur.

## Organisation des fichiers

- composant/ : les composants du jeu, cellules, états et grille
- service/ : la logique, jeu, règles, options, lecture et écriture des grilles
- interface/ : les modes d'exécution et l'affichage
- tests/ : les tests unitaires
- exemples/ : des grilles de départ
- docs/ : les diagrammes
- main.cpp : le programme principal

Chaque classe a son fichier .hpp et son fichier .cpp dans le même dossier.

Les classes sont réparties en trois couches :

- composant : EtatCellule, EtatVivant, EtatMort, Cellule, Grille
- service : Jeu, Regle, RegleConway, Options, LecteurGrille, EcrivainGrille
- interface : ModeExecution, ModeConsole, ModeGraphique, VueGrille

Les diagrammes sont dans docs/diagrammes.md
