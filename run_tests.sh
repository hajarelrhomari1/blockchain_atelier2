#!/bin/bash

# Nom de l'executable
EXECUTABLE="atelier2"

# Fichiers sources
SOURCES="main.cpp CellularAutomaton.cpp"

# Options de compilation C++ (g++ est le compilateur standard)
# -std=c++17: Utilise la norme C++17
# -Wall: Active tous les avertissements
# -O2: Optimisation de niveau 2
# -o: Nom de l'executable
# -lstdc++fs: Pour les fonctions de systeme de fichiers (si besoin, mais inclus par securite)
COMPILER_OPTIONS="-std=c++17 -Wall -O2"

echo "--- Compilation des fichiers sources C++ ---"
g++ $COMPILER_OPTIONS $SOURCES -o $EXECUTABLE

# Verifie si la compilation a reussi
if [ $? -ne 0 ]; then
    echo "Erreur de compilation. Veuillez corriger les erreurs dans les fichiers C++."
    exit 1
fi

echo "Compilation reussie. Execution des tests..."

# Execution de l'executable avec l'argument "test" pour lancer les tests
./$EXECUTABLE test

# Nettoyage (optionnel)
# echo "Nettoyage des fichiers temporaires..."
# rm -f $EXECUTABLE

echo "--- Tests termines ---"
