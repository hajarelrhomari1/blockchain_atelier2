#ifndef CELLULARAUTOMATON_H
#define CELLULARAUTOMATON_H

#include <iostream>
#include <vector>
#include <string>
#include <cstdint>

// Alias pour l'état d'une cellule (binaire)
using State = bool;
// Alias pour l'état de l'automate (vecteur de bits)
using CellularState = std::vector<State>;

/**
 * @brief Initialise l'état de l'automate à partir d'une chaîne de caractères.
 * 
 * Cette fonction est une étape préparatoire pour la fonction de hachage.
 * Elle convertit la chaîne d'entrée en un vecteur de bits (CellularState).
 * 
 * @param input La chaîne d'entrée (par exemple, les données du bloc).
 * @return CellularState Le vecteur de bits représentant l'état initial.
 */
CellularState init_state(const std::string& input);

/**
 * @brief Applique la règle de transition de l'automate cellulaire.
 * 
 * Calcule l'état suivant de l'automate en fonction de l'état actuel et de la règle.
 * 
 * @param current_state L'état actuel de l'automate.
 * @param rule La règle de l'automate (par exemple, 30, 90, 110).
 * @return CellularState L'état suivant de l'automate.
 */
CellularState evolve(const CellularState& current_state, uint32_t rule);

/**
 * @brief Implémente la fonction de hachage basée sur l'automate cellulaire.
 * 
 * Convertit l'entrée en état initial, applique la fonction evolve() un nombre de fois
 * donné, et produit un hash de 256 bits.
 * 
 * @param input La chaîne d'entrée à hacher (données du bloc).
 * @param rule La règle de l'automate à utiliser (par exemple, 30).
 * @param steps Le nombre d'itérations de l'évolution.
 * @return std::string Le hash final de 256 bits (encodé en hexadécimal ou binaire).
 */
std::string ac_hash(const std::string& input, uint32_t rule, size_t steps);

// --- Fonctions utilitaires pour la partie 4 et 5 (Analyse) ---

/**
 * @brief Calcule le pourcentage de bits différents entre deux chaînes de hash (Effet Avalanche).
 * 
 * @param hash1 Le premier hash.
 * @param hash2 Le second hash.
 * @return double Le pourcentage de bits différents (distance de Hamming normalisée).
 */
double calculate_avalanche_effect(const std::string& hash1, const std::string& hash2);

/**
 * @brief Calcule le pourcentage de bits à '1' dans un hash donné (Uniformité).
 * 
 * @param hash Le hash à analyser.
 * @return double Le pourcentage de bits à '1'.
 */
double calculate_uniformity(const std::string& hash);

#endif // CELLULARAUTOMATON_H
