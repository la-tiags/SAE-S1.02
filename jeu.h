/**
 * @file jeu.h
 * @brief Déclarations liées au déroulement principal du jeu.
 *
 * Ce fichier contient la fonction permettant de lancer le jeu
 * à partir des arguments de la ligne de commande et d’un fichier
 * de configuration.
 *
 * @author Karmadi Joaquim
 * @date 2026
 */
#pragma once
#include "config.h"


 /**
  * @brief Lance le jeu principal.
  *
  * Cette fonction initialise la configuration du jeu à partir
  * du fichier fourni, puis exécute la logique principale du jeu.
  *
  * @param argc Nombre d’arguments de la ligne de commande
  * @param argv Tableau des arguments
  * @param config_file Nom du fichier de configuration à utiliser
  */
void lancer_jeu(int argc, char* argv[], const char * config_file);
/*void lancer_tests(Config* cfg);*/