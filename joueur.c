#pragma warning(disable : 4996)
#include "joueur.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

void liberer_joueurs(Joueur* j) {
    free(j);
}

void afficher_scores(Joueur* j, int nb) {
    for (int i = 0; i < nb; i++) {
        printf("%s %d\n", j[i].nom, j[i].score);
    }
}
