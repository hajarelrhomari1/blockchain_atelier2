#include "CellularAutomaton.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

// --- Fonctions de l'Automate Cellulaire (Question 1) ---

/**
 * @brief Convertit une chaîne de caractères en un vecteur de bits.
 * 
 * Implémentation de la Question 2.2 : Décrire le mode de conversion.
 * Ici, chaque caractère est converti en 8 bits.
 * 
 * @param input La chaîne d'entrée.
 * @return CellularState Le vecteur de bits.
 */
CellularState init_state(const std::string& input) {
    CellularState state;
    for (char c : input) {
        // Convertit chaque caractère en 8 bits
        for (int i = 7; i >= 0; --i) {
            state.push_back((c >> i) & 1);
        }
    }
    return state;
}

/**
 * @brief Applique la règle de transition de l'automate cellulaire 1D (r=1).
 * 
 * Implémentation de la Question 1.2.
 * 
 * @param current_state L'état actuel de l'automate.
 * @param rule La règle de l'automate (par exemple, 30, 90, 110).
 * @return CellularState L'état suivant de l'automate.
 */
CellularState evolve(const CellularState& current_state, uint32_t rule) {
    // La taille de l'automate reste fixe pour le hachage.
    size_t size = current_state.size();
    if (size == 0) return {};

    CellularState next_state(size);

    for (size_t i = 0; i < size; ++i) {
        // Voisinage r=1 : cellule de gauche, cellule elle-même, cellule de droite.
        // Utilisation de l'opérateur modulo pour la topologie cyclique.
        State left = current_state[(i + size - 1) % size];
        State center = current_state[i];
        State right = current_state[(i + 1) % size];

        // Construction de l'index de 3 bits (LCR)
        // Exemple : 110 (6) -> index 6
        int pattern = (left << 2) | (center << 1) | right;

        // La règle est un entier de 8 bits. Le bit à l'index 'pattern' est le nouvel état.
        // Exemple : pour Rule 30 (00011110), si pattern=6 (110), on regarde le 6ème bit (en partant de 0).
        // (rule >> pattern) & 1
        next_state[i] = (rule >> pattern) & 1;
    }

    return next_state;
}

/**
 * @brief Convertit un vecteur de bits en une chaîne hexadécimale.
 * 
 * @param bits Le vecteur de bits (doit être un multiple de 4).
 * @return std::string La chaîne hexadécimale.
 */
std::string bits_to_hex(const CellularState& bits) {
    std::stringstream ss;
    // Assurez-vous que la taille est un multiple de 4 pour la conversion hexadécimale
    size_t padded_size = bits.size() + (4 - (bits.size() % 4)) % 4;
    
    for (size_t i = 0; i < padded_size; i += 4) {
        int value = 0;
        for (int j = 0; j < 4; ++j) {
            // Gère le padding pour la fin si nécessaire
            if (i + j < bits.size()) {
                value = (value << 1) | bits[i + j];
            } else {
                value = (value << 1) | 0; // Ajout de 0 pour le padding
            }
        }
        ss << std::hex << std::setw(1) << value;
    }
    return ss.str();
}

// --- Fonction de Hachage (Question 2) ---

/**
 * @brief Implémente la fonction de hachage basée sur l'automate cellulaire.
 * 
 * Implémentation de la Question 2.1.
 * Implémentation de la Question 2.3 : Processus pour produire un hash final fixe de 256 bits.
 * 
 * @param input La chaîne d'entrée à hacher.
 * @param rule La règle de l'automate à utiliser.
 * @param steps Le nombre d'itérations de l'évolution.
 * @return std::string Le hash final de 256 bits (encodé en hexadécimal).
 */
std::string ac_hash(const std::string& input, uint32_t rule, size_t steps) {
    // 1. Convertir l'entrée en état initial (Question 2.2)
    CellularState current_state = init_state(input);

    // Si l'entrée est vide, on utilise un état initial par défaut (par exemple, un seul bit à 1)
    if (current_state.empty()) {
        current_state.push_back(1);
    }
    
    // Pour obtenir un hash de 256 bits, nous devons nous assurer que l'état final
    // est de 256 bits. Pour simplifier, nous allons tronquer/padder l'état final
    // ou ajuster la taille de l'automate.
    // Une approche plus robuste serait d'utiliser une fonction de compression ou
    // d'appliquer le hachage par blocs sur l'entrée, mais pour un atelier, nous
    // allons simplement utiliser l'état final après 'steps' itérations.

    // 2. Évolution de l'automate
    for (size_t s = 0; s < steps; ++s) {
        current_state = evolve(current_state, rule);
    }

    // 3. Produire un hash final fixe de 256 bits (Question 2.3)
    // Pour simplifier, nous allons utiliser les 256 premiers bits de l'état final.
    // Si l'état est plus petit, on padde avec des zéros.
    CellularState final_state;
    size_t target_bits = 256;
    
    if (current_state.size() >= target_bits) {
        final_state.assign(current_state.begin(), current_state.begin() + target_bits);
    } else {
        final_state = current_state;
        final_state.resize(target_bits, 0); // Padding avec des zéros
    }

    // 4. Convertir les 256 bits en une chaîne hexadécimale (64 caractères)
    return bits_to_hex(final_state);
}

// --- Fonctions utilitaires pour l'Analyse (Questions 5 et 6) ---

/**
 * @brief Calcule le pourcentage de bits différents entre deux chaînes de hash (Effet Avalanche).
 * 
 * Implémentation de la Question 5.1.
 * 
 * @param hash1 Le premier hash (hexadécimal).
 * @param hash2 Le second hash (hexadécimal).
 * @return double Le pourcentage de bits différents.
 */
double calculate_avalanche_effect(const std::string& hash1, const std::string& hash2) {
    // Pour la simplicité, on suppose que les hashes sont de même longueur et en hexadécimal.
    if (hash1.length() != hash2.length()) return -1.0;

    int total_bits = hash1.length() * 4; // 1 caractère hex = 4 bits
    int diff_bits = 0;

    for (size_t i = 0; i < hash1.length(); ++i) {
        // Convertir les caractères hexadécimaux en valeurs numériques
        int val1 = std::stoi(hash1.substr(i, 1), nullptr, 16);
        int val2 = std::stoi(hash2.substr(i, 1), nullptr, 16);

        // XOR pour trouver les bits différents, puis compter les bits à 1 (population count)
        int xor_val = val1 ^ val2;
        
        // Compte le nombre de bits à 1 dans xor_val (population count)
        // Méthode simple pour 4 bits:
        for (int j = 0; j < 4; ++j) {
            if ((xor_val >> j) & 1) {
                diff_bits++;
            }
        }
    }

    return (double)diff_bits / total_bits * 100.0;
}

/**
 * @brief Calcule le pourcentage de bits à '1' dans un hash donné (Uniformité).
 * 
 * Implémentation de la Question 6.1.
 * 
 * @param hash Le hash à analyser (hexadécimal).
 * @return double Le pourcentage de bits à '1'.
 */
double calculate_uniformity(const std::string& hash) {
    int total_bits = hash.length() * 4;
    int count_ones = 0;

    for (char c : hash) {
        int val = std::stoi(std::string(1, c), nullptr, 16);
        // Compte le nombre de bits à 1 dans la valeur (population count)
        for (int j = 0; j < 4; ++j) {
            if ((val >> j) & 1) {
                count_ones++;
            }
        }
    }

    return (double)count_ones / total_bits * 100.0;
}

// --- Fonction principale (pour les tests) ---

// NOTE: La fonction main sera implémentée dans un fichier séparé (main.cpp)
// pour simuler l'intégration à la blockchain et exécuter les tests.
// Le code de la blockchain existante n'est pas fourni, nous allons donc
// créer un environnement de test simple.
