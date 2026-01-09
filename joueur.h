#pragma once

#define MAX_NOM_JOUEUR 20

typedef struct {
    char nom[MAX_NOM_JOUEUR];
    int score;
    int peut_jouer;  // 1 si le joueur peut jouer, 0 sinon
} Joueur;

Joueur* creer_joueurs(int nb, char* noms[]);
void liberer_joueurs(Joueur* j, int nb_joueurs);
void afficher_scores(Joueur* j, int nb);
