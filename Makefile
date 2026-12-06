# Compilation du projet. Une seule commande : make
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I. -Iinclude -Icomposant -Isercice -IInterface
SFML = -lsfml-graphics -lsfml-window -lsfml-system

# Classes du jeu, sans affichage graphique.
COEUR = composant/EtatCellule.cpp composant/Cellule.cpp composant/Grille.cpp \
        sercice/Jeu.cpp sercice/LecteurGrille.cpp sercice/EcrivainGrille.cpp \
        sercice/Options.cpp sercice/TestGrille.cpp Interface/ModeConsole.cpp

# Affichage graphique SFML.
GRAPHIQUE = Interface/ModeGraphique.cpp Interface/VueGrille.cpp

.PHONY: all test clean

all: jeu_de_la_vie

jeu_de_la_vie: main.cpp $(COEUR) $(GRAPHIQUE)
	$(CXX) $(CXXFLAGS) main.cpp $(COEUR) $(GRAPHIQUE) -o jeu_de_la_vie $(SFML)

tests_jeu: tests/tests.cpp $(COEUR)
	$(CXX) $(CXXFLAGS) tests/tests.cpp $(COEUR) -o tests_jeu

test: tests_jeu
	./tests_jeu

clean:
	rm -f jeu_de_la_vie tests_jeu