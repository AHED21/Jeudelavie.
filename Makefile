# Compilation du projet. Une seule commande : make
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -I.
SFML = -lsfml-graphics -lsfml-window -lsfml-system

COMPOSANT = composant/EtatCellule.cpp composant/Cellule.cpp composant/Grille.cpp

SERVICE = service/Jeu.cpp service/LecteurGrille.cpp service/EcrivainGrille.cpp \
          service/Options.cpp service/TestGrille.cpp

INTERFACE = interface/ModeConsole.cpp
INTERFACE_SFML = interface/ModeGraphique.cpp interface/VueGrille.cpp

COEUR = $(COMPOSANT) $(SERVICE) $(INTERFACE)

.PHONY: all test clean

all: jeu_de_la_vie

jeu_de_la_vie: main.cpp $(COEUR) $(INTERFACE_SFML)
	$(CXX) $(CXXFLAGS) main.cpp $(COEUR) $(INTERFACE_SFML) -o jeu_de_la_vie $(SFML)

tests_jeu: tests/tests.cpp $(COEUR)
	$(CXX) $(CXXFLAGS) tests/tests.cpp $(COEUR) -o tests_jeu

test: tests_jeu
	./tests_jeu

clean:
	rm -f jeu_de_la_vie tests_jeu
