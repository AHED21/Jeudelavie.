# Diagrammes du projet

Les classes sont rangees en trois couches, qui correspondent aux dossiers du projet : composant, service et interface.

La fonction verifierGrille, declaree dans service/TestGrille.hpp, n'apparait pas dans le diagramme : c'est une fonction libre, pas une classe.

## Diagramme de classes

```mermaid
classDiagram
    direction TB

    %% ===== Composants =====
    class Jeu {
        -Grille grille_
        -unique_ptr~IRegle~ regle_
        -int iteration_
        -bool stable_
        +Jeu(Grille, unique_ptr~IRegle~)
        +avancer() void
        +estStable() bool
        +getIteration() int
        +getGrille() Grille
    }
    class Grille {
        -int lignes_
        -int colonnes_
        -vector~Cellule~ cellules_
        +Grille(int lignes, int colonnes)
        +getLignes() int
        +getColonnes() int
        +getCellule(int l, int c) Cellule
        +compterVoisinesVivantes(int l, int c) int
        +actualiser() bool
        +operator==(Grille) bool
    }
    class Cellule {
        -IEtatCellule* etat_
        -IEtatCellule* etatSuivant_
        +Cellule()
        +estVivante() bool
        +getEtat() IEtatCellule
        +preparer(IEtatCellule) void
        +actualiser() bool
    }

    %% ===== Interfaces =====
    class IEtatCellule {
        <<interface>>
        +estVivante() bool*
    }
    class IRegle {
        <<interface>>
        +prochainEtat(IEtatCellule, int voisines) IEtatCellule*
    }
    class ILecteurGrille {
        <<interface>>
        +lire(string chemin) Grille*
    }
    class IEcrivainGrille {
        <<interface>>
        +ecrire(Grille, string chemin) void*
    }
    class IModeExecution {
        <<interface>>
        +executer(Jeu) void*
    }

    %% ===== Services =====
    class EtatVivant {
        +instance() EtatVivant$
        +estVivante() bool
    }
    class EtatMort {
        +instance() EtatMort$
        +estVivante() bool
    }
    class RegleConway {
        +prochainEtat(IEtatCellule, int voisines) IEtatCellule
    }
    class LecteurFichierGrille {
        +lire(string chemin) Grille
        +lire(istream) Grille
    }
    class EcrivainFichierGrille {
        +ecrire(Grille, string chemin) void
        +ecrire(Grille, ostream) void
    }
    class ModeConsole {
        -IEcrivainGrille ecrivain_
        -int nbIterations_
        -string dossierSortie_
        +ModeConsole(IEcrivainGrille, int, string)
        +executer(Jeu) void
    }
    class ModeGraphique {
        -int delaiMs_
        +ModeGraphique(int delaiMs)
        +executer(Jeu) void
    }
    class Application {
        -unique_ptr~ILecteurGrille~ lecteur_
        -unique_ptr~IModeExecution~ mode_
        +lancer(int argc, char** argv) int
    }
    class TestUnitaire {
        +verifier(Grille initiale, Grille attendue, int n) bool
    }

    %% ===== Relations =====
    Jeu *-- Grille : possède
    Grille *-- "n" Cellule : possède
    Cellule --> IEtatCellule : état courant
    Jeu o-- IRegle : utilise

    IEtatCellule <|.. EtatVivant
    IEtatCellule <|.. EtatMort
    IRegle <|.. RegleConway
    ILecteurGrille <|.. LecteurFichierGrille
    IEcrivainGrille <|.. EcrivainFichierGrille
    IModeExecution <|.. ModeConsole
    IModeExecution <|.. ModeGraphique

    Application o-- ILecteurGrille
    Application o-- IModeExecution
    ModeConsole --> IEcrivainGrille
    ModeConsole ..> Jeu
    ModeGraphique ..> Jeu
    TestUnitaire ..> Jeu
    TestUnitaire ..> Grille
    RegleConway ..> EtatVivant
    RegleConway ..> EtatMort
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
