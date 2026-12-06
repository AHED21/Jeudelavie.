# Diagrammes du projet

Les classes sont rangees en trois couches, qui correspondent aux dossiers du projet : composant, service et interface.

La fonction verifierGrille, declaree dans service/TestGrille.hpp, n'apparait pas dans le diagramme : c'est une fonction libre, pas une classe.

## Diagramme de classes

```mermaid
classDiagram
    namespace Composant {
        class EtatCellule {
            <<abstraite>>
            +estVivant()* bool
            +suivant(Regle regle, int voisinsVivants)* EtatCellule
        }
        class EtatVivant {
            +instance()$ EtatVivant
            +estVivant() bool
            +suivant(Regle regle, int voisinsVivants) EtatCellule
        }
        class EtatMort {
            +instance()$ EtatMort
            +estVivant() bool
            +suivant(Regle regle, int voisinsVivants) EtatCellule
        }
        class Cellule {
            -EtatCellule* etat_
            -EtatCellule* prochain_
            +Cellule(bool vivante)
            +estVivante() bool
            +definirVivante(bool vivante) void
            +preparer(Regle regle, int voisinsVivants) void
            +appliquer() bool
        }
        class Grille {
            -size_t lignes_
            -size_t colonnes_
            -vector~Cellule~ cellules_
            +Grille(size_t lignes, size_t colonnes)
            +lignes() size_t
            +colonnes() size_t
            +estVivante(size_t ligne, size_t colonne) bool
            +definir(size_t ligne, size_t colonne, bool vivante) void
            +voisinsVivants(size_t ligne, size_t colonne) int
            +evoluer(Regle regle) bool
            +operator==(Grille autre) bool
            -index(size_t ligne, size_t colonne) size_t
            -compterVoisins(size_t ligne, size_t colonne) int
        }
    }
    namespace Service {
        class Regle {
            <<abstraite>>
            +survit(int voisinsVivants)* bool
            +nait(int voisinsVivants)* bool
        }
        class RegleConway {
            +survit(int voisinsVivants) bool
            +nait(int voisinsVivants) bool
        }
        class Jeu {
            -Grille grille_
            -unique_ptr~Regle~ regle_
            -size_t iteration_
            -bool stable_
            +Jeu(Grille grille, unique_ptr~Regle~ regle)
            +avancer() bool
            +grille() Grille
            +iteration() size_t
            +estStable() bool
        }
        class LecteurGrille {
            +lire(istream flux) Grille
            +lireFichier(path chemin) Grille
        }
        class ErreurFormat {
            <<exception>>
        }
        class EcrivainGrille {
            +ecrire(ostream flux, Grille grille) void
            +ecrireFichier(path chemin, Grille grille) void
        }
        class Options {
            <<structure>>
            +Mode mode
            +path fichierEntree
            +path fichierAttendu
            +size_t iterations
            +milliseconds delai
            +analyser(vector~string~ arguments)$ Options
            +aide()$ string
        }
    }
    namespace Interface {
        class ModeExecution {
            <<abstraite>>
            +executer(Jeu jeu)* void
        }
        class ModeConsole {
            -path dossier_
            -size_t iterationsMax_
            -ostream journal_
            -EcrivainGrille ecrivain_
            +ModeConsole(path dossierSortie, size_t iterationsMax, ostream journal)
            +executer(Jeu jeu) void
            +dossierPour(path fichierEntree)$ path
            -preparerDossier() void
        }
        class ModeGraphique {
            -milliseconds delai_
            -size_t iterationsMax_
            -bool enPause_
            +ModeGraphique(milliseconds delai, size_t iterationsMax)
            +executer(Jeu jeu) void
            -traiterEvenements(RenderWindow fenetre) void
            -traiterTouche(Key touche, RenderWindow fenetre) void
            -estTermine(Jeu jeu) bool
            -actualiserTitre(RenderWindow fenetre, Jeu jeu) void
        }
        class VueGrille {
            -vector~RectangleShape~ carres_
            +actualiser(Grille grille, float marge) void
            -draw(RenderTarget cible, RenderStates etats) void
        }
    }
    EtatCellule <|-- EtatVivant
    EtatCellule <|-- EtatMort
    Regle <|-- RegleConway
    ModeExecution <|-- ModeConsole
    ModeExecution <|-- ModeGraphique
    Cellule --> EtatCellule : etat_ et prochain_
    Grille "1" *-- "many" Cellule
    Jeu "1" *-- "1" Grille
    Jeu "1" *-- "1" Regle
    ModeConsole "1" *-- "1" EcrivainGrille
    EtatCellule ..> Regle : interroge
    ModeConsole ..> Jeu : fait avancer
    ModeGraphique ..> Jeu : fait avancer
    ModeGraphique ..> VueGrille : dessine avec
    VueGrille ..> Grille : lit
    LecteurGrille ..> Grille : construit
    LecteurGrille ..> ErreurFormat : leve
    EcrivainGrille ..> Grille : ecrit
```

## Diagramme de sequence (mode console)

```mermaid
sequenceDiagram
    actor U as Utilisateur
    participant M as main
    participant O as Options
    participant L as LecteurGrille
    participant J as Jeu
    participant MC as ModeConsole
    participant G as Grille
    participant C as Cellule
    participant E as EtatCellule
    participant R as Regle
    participant W as EcrivainGrille

    U->>M: lance le programme (fichier, options)
    M->>O: analyser(arguments)
    O-->>M: options
    M->>L: lireFichier(chemin)
    L-->>M: Grille
    M->>J: Jeu(grille, RegleConway)
    M->>MC: executer(jeu)
    loop tant que iteration < iterationsMax et avancer() vaut true
        MC->>J: avancer()
        J->>G: evoluer(regle)
        loop chaque cellule (phase 1 : preparer)
            G->>G: voisinsVivants(ligne, colonne)
            G->>C: preparer(regle, voisinsVivants)
            C->>E: suivant(regle, voisinsVivants)
            E->>R: survit(v) ou nait(v)
            R-->>E: bool
            E-->>C: prochain état
        end
        loop chaque cellule (phase 2 : appliquer)
            G->>C: appliquer()
        end
        G-->>J: true si au moins une cellule a changé
        J-->>MC: true (ou false si l'automate est stable)
        MC->>W: ecrireFichier(iteration_NNNN.txt, grille)
    end
    MC-->>U: message de fin et dossier de résultats```

## Diagramme d'activite

```mermaid
flowchart TD
    A([Début]) --> B[Analyser les arguments - Options]
    B --> C{Arguments valides ?}
    C -- Non --> X[Afficher l'erreur et l'aide, code 2]
    X --> Z([Fin])
    C -- Oui --> D{Option --aide ?}
    D -- Oui --> Y[Afficher l'aide]
    Y --> Z
    D -- Non --> E[Lire le fichier d'entrée - LecteurGrille]
    E --> F{Fichier et format valides ?}
    F -- Non --> X2[Afficher l'erreur, code 2]
    X2 --> Z
    F -- Oui --> H[Initialiser Jeu avec RegleConway]
    H --> G{Mode vérification ?}
    G -- Oui --> V[Faire évoluer n itérations et comparer à la grille attendue]
    V --> W{Grille égale à l'attendue ?}
    W -- Oui --> OK[Afficher OK]
    OK --> Z
    W -- Non --> KO[Afficher ÉCHEC, code 1]
    KO --> Z
    G -- Non --> I{Mode graphique ?}
    I -- Oui --> J[Ouvrir la fenêtre SFML - ModeGraphique]
    I -- Non --> K[Créer le dossier <nom>_out - ModeConsole]
    J --> L
    K --> L
    L[Avancer d'une génération] --> N[Écrire iteration_NNNN.txt ou dessiner la grille]
    N --> M{La grille a changé ?}
    M -- Non --> S[Automate stable]
    S --> Z
    M -- Oui --> P{Nombre max d'itérations atteint ?}
    P -- Non --> L
    P -- Oui --> T[Fin de simulation]
    T --> Z```
