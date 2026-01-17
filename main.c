/**
 * @file main.c
 * @brief Point d’entrée principal du programme.
 *
 * Ce fichier initialise le générateur de nombres aléatoires,
 * gère les arguments de la ligne de commande et lance le jeu
 * à partir d’un fichier de configuration.
 *
 * @author Karmadi Joaquim
 * @date 2026
 */
#include "jeu.h"
#include <stdlib.h>
#include <time.h>



 /**
  * @brief Fonction principale du programme.
  *
  * Initialise le générateur aléatoire, récupère le nom du fichier
  * de configuration (par défaut "crazy.cfg") et lance le jeu.
  *
  * @param argc Nombre d’arguments de la ligne de commande
  * @param argv Tableau des arguments
  * @return Code de retour du programme
  */
int main(int argc, char* argv[]) {
    srand((unsigned int)time(NULL));
    const char* config_file = "crazy.cfg";
    if (argc > 1) config_file = argv[1]; // permet de passer un fichier différent
    lancer_jeu(argc, argv, config_file);
    return 0;
}

