/**
 * @file config.h
 * @brief Structures et fonctions liées à la configuration du jeu.
 *
 * Ce fichier définit la structure Config ainsi que les fonctions
 * permettant de charger et de libérer une configuration depuis
 * un fichier texte.
 *
 * La configuration contient la liste des animaux (allouée
 * dynamiquement) et la liste des instructions autorisées.
 *
 * @author Karmadi Joaquim
 * @date 2026
 */
#pragma once


 /**
  * @brief Nombre maximal d’instructions autorisées.
  */
#define MAX_ORDRES 5


  /**
   * @brief Structure contenant la configuration du jeu.
   *
   * - animaux : tableau dynamique de chaînes de caractères
   * - ordres : tableau fixe des instructions autorisées (KI, LO, MA, etc.)
   */
typedef struct {
    int nb_animaux;
    char** animaux; // Tableau de chaines de caractères alloué dynamiquement

    int nb_ordres;
    char ordres[MAX_ORDRES][3]; // KI, LO, MA, etc.

} Config;

/**
 * @brief Charge une configuration depuis un fichier.
 *
 * Lit un fichier texte et remplit la structure Config avec
 * la liste des animaux et des instructions.
 *
 * @param nom_fichier Nom du fichier de configuration
 * @param cfg Structure Config à remplir
 * @return 1 si le chargement a réussi, 0 sinon
 */
int charger_config(const char* nom_fichier, Config* cfg);

/**
 * @brief Libère la mémoire associée à une configuration.
 *
 * Libère toutes les allocations dynamiques liées aux animaux.
 *
 * @param cfg Configuration à libérer
 */
void liberer_config(Config* cfg);
