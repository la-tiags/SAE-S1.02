/**
 * @file joueur.c
 * @brief Gestion des joueurs et des scores.
 *
 * Ce fichier contient les fonctions permettant de créer,
 * libérer et afficher les joueurs du jeu.
 */
#pragma warning(disable : 4996)
#include "joueur.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


 /**
  * @brief Crée dynamiquement un tableau de joueurs.
  *
  * Initialise les noms, scores et autorisations de jeu.
  *
  * @param nb Nombre de joueurs
  * @param noms Tableau des noms des joueurs
  * @return Pointeur vers le tableau de joueurs alloué
  */
Joueur* creer_joueurs(int nb, char* noms[]) {
    Joueur* joueurs = malloc(nb * sizeof(Joueur));
    if (!joueurs) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < nb; i++) {
        strncpy(joueurs[i].nom, noms[i], MAX_NOM_JOUEUR - 1);
        joueurs[i].nom[MAX_NOM_JOUEUR - 1] = '\0';
        joueurs[i].score = 0;
        joueurs[i].peut_jouer = 1;  // tous peuvent jouer au départ
    }

    return joueurs;
}


/**
 * @brief Libère la mémoire allouée pour les joueurs.
 *
 * @param j Tableau de joueurs
 */

void liberer_joueurs(Joueur* j) {
    free(j);
}


/**
 * @brief Affiche les scores de tous les joueurs.
 *
 * @param j Tableau de joueurs
 * @param nb Nombre de joueurs
 */
void afficher_scores(Joueur* j, int nb) {
    for (int i = 0; i < nb; i++) {
        printf("%s %d\n", j[i].nom, j[i].score);
    }
}
