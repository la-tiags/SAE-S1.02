/**
 * @file config.c
 * @brief Chargement et gestion de la configuration du jeu.
 *
 * Ce module permet de charger un fichier de configuration contenant
 * la liste des animaux et des instructions autorisées, ainsi que de
 * libérer correctement la mémoire associée.
 *
 * Les animaux sont stockés dynamiquement sans limite de nombre,
 * tandis que le nombre d’instructions est limité par MAX_ORDRES.
 *
 * @author Karmadi Joaquim
 * @date 2026
 */
#include "config.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h> // Pour malloc, realloc, free
#pragma warning (disable : 4996)


 /**
  * @brief Charge la configuration depuis un fichier.
  *
  * Le fichier de configuration doit contenir :
  * - une première ligne listant les animaux (séparés par des espaces)
  * - une seconde ligne listant les instructions (KI, LO, SO, NI, MA)
  *
  * La fonction alloue dynamiquement la mémoire nécessaire pour stocker
  * les animaux. Le nombre d’instructions est limité à MAX_ORDRES.
  *
  * @param nom_fichier Nom du fichier de configuration
  * @param cfg Structure Config à remplir
  * @return 1 si le chargement a réussi, 0 sinon
  */
int charger_config(const char* nom_fichier, Config* cfg) {
    FILE* f = fopen(nom_fichier, "r");
    if (!f) return 0;

    char ligne[1024]; // Augmenter la taille pour lire des lignes plus longues

    // Initialisation
    cfg->animaux = NULL;
    cfg->nb_animaux = 0;

    // Lire les animaux (1ère ligne)
    if (fgets(ligne, sizeof(ligne), f)) {
        char* token = strtok(ligne, " \n\r");
        while (token) {
            // Agrandir le tableau de pointeurs
            char** temp = realloc(cfg->animaux, (cfg->nb_animaux + 1) * sizeof(char*));
            if (!temp) {
                // Gérer l'échec de réallocation
                liberer_config(cfg); // Libérer ce qui a déjà été alloué
                fclose(f);
                return 0;
            }
            cfg->animaux = temp;

            // Allouer de la mémoire pour la nouvelle chaîne
            cfg->animaux[cfg->nb_animaux] = malloc(strlen(token) + 1);
            if (!cfg->animaux[cfg->nb_animaux]) {
                // Gérer l'échec d'allocation
                liberer_config(cfg);
                fclose(f);
                return 0;
            }
            strcpy(cfg->animaux[cfg->nb_animaux], token);
            cfg->nb_animaux++;
            token = strtok(NULL, " \n\r");
        }
    }

    if (fgets(ligne, sizeof(ligne), f)) {
        cfg->nb_ordres = 0;
        char* token = strtok(ligne, " \n\r");

        while (token) {

            // trop d'ordres
            if (cfg->nb_ordres >= MAX_ORDRES) {
                printf("Erreur config : trop d'ordres (max %d)\n", MAX_ORDRES);
                fclose(f);
                liberer_config(cfg);
                return 0;
            }

            // ordre inconnu
            if (strcmp(token, "KI") != 0 &&
                strcmp(token, "LO") != 0 &&
                strcmp(token, "SO") != 0 &&
                strcmp(token, "NI") != 0 &&
                strcmp(token, "MA") != 0) {

                printf("Erreur config : ordre inconnu (%s)\n", token);
                fclose(f);
                liberer_config(cfg);
                exit(0);
            }

            // ordre valide
            strncpy(cfg->ordres[cfg->nb_ordres], token, 2);
            cfg->ordres[cfg->nb_ordres][2] = '\0';
            cfg->nb_ordres++;

            token = strtok(NULL, " \n\r");
        }
    }

    fclose(f);
    return (cfg->nb_animaux > 0 && cfg->nb_ordres > 0);
}


/**
 * @brief Libère la mémoire associée à une configuration.
 *
 * Libère l’ensemble des chaînes correspondant aux animaux ainsi que
 * le tableau de pointeurs associé.
 *
 * @param cfg Configuration à libérer
 */
void liberer_config(Config* cfg) {
    if (cfg) {
        if (cfg->animaux) {
            for (int i = 0; i < cfg->nb_animaux; i++) {
                free(cfg->animaux[i]);
            }
            free(cfg->animaux);
        }
        cfg->animaux = NULL;
        cfg->nb_animaux = 0;
    }
}
