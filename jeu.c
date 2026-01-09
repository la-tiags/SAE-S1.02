#pragma warning(disable : 4996)
#include "jeu.h"
#include "joueur.h"
#include "carte.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <assert.h>

#define MAX_SAISIE 100

// Sépare la saisie en nom et séquence
int parser_saisie(const char* saisie, char* nom, char* sequence) {
    return sscanf(saisie, "%s %s", nom, sequence) == 2;
}

void afficher_ordres_explication(const Config* cfg) {
    printf("Ordres possibles :\n");

    for (int i = 0; i < cfg->nb_ordres; i++) {
        printf("%s ", cfg->ordres[i]);

        if (strcmp(cfg->ordres[i], "KI") == 0)
            printf("(B -> R)");
        else if (strcmp(cfg->ordres[i], "LO") == 0)
            printf("(B <- R)");
        else if (strcmp(cfg->ordres[i], "SO") == 0)
            printf("(B <-> R)");
        else if (strcmp(cfg->ordres[i], "NI") == 0)
            printf("(B ^)");
        else if (strcmp(cfg->ordres[i], "MA") == 0)
            printf("(R ^)");
        else
            printf("(?)");

        if (i < cfg->nb_ordres - 1)
            printf(" | ");
    }
    printf("\n\n");
}

int factorielle(int n) {
    if (n <= 1) return 1;
    return n * factorielle(n - 1);
}

// Trouve l'index du joueur correspondant
int trouver_joueur(Joueur* joueurs, int nb, const char* nom) {
    for (int i = 0; i < nb; i++) {
        if (strcmp(joueurs[i].nom, nom) == 0)
            return i;
    }
    return -1;
}

// Vérifie qu'une instruction est valide en fonction de la config
int instruction_valide(const char* instr, const Config* cfg) {
    for (int i = 0; i < cfg->nb_ordres; i++) {
        if (strcmp(instr, cfg->ordres[i]) == 0) return 1;
    }
    return 0;
}

// Retourne le nombre de joueurs encore actifs
int nb_joueurs_actifs(Joueur* j, int nb_joueurs) {
    int cnt = 0;
    for (int i = 0; i < nb_joueurs; i++)
        if (j[i].peut_jouer) cnt++;
    return cnt;
}

// Retourne l'index du joueur seul actif (-1 si plusieurs)
int joueur_seul_actif(Joueur* j, int nb_joueurs) {
    int idx = -1;
    for (int i = 0; i < nb_joueurs; i++) {
        if (j[i].peut_jouer) {
            if (idx != -1) return -1; // plus d’un joueur actif
            idx = i;
        }
    }
    return idx;
}

// Applique la séquence du joueur sur une copie de la carte de départ et compare à la carte finale attendue
int verifier_carte_joueur(const char* sequence, Carte* depart, const Carte* arrivee_attendue, const Config* cfg) {
    Carte carte_joueur;
    // Copier la carte de départ
    carte_joueur.nb_bleu = depart->nb_bleu;
    carte_joueur.nb_rouge = depart->nb_rouge;
    carte_joueur.bleu = malloc(carte_joueur.nb_bleu * sizeof(int));
    carte_joueur.rouge = malloc(carte_joueur.nb_rouge * sizeof(int));
    memcpy(carte_joueur.bleu, depart->bleu, carte_joueur.nb_bleu * sizeof(int));
    memcpy(carte_joueur.rouge, depart->rouge, carte_joueur.nb_rouge * sizeof(int));

    int len = strlen(sequence);
    if (len % 2 != 0) { // chaque instruction = 2 caractères
        liberer_carte(&carte_joueur);
        return -1; // instruction invalide
    }

    int nb_instr = len / 2;
    for (int i = 0; i < nb_instr; i++) {
        char instr[3];
        instr[0] = sequence[2 * i];
        instr[1] = sequence[2 * i + 1];
        instr[2] = '\0';

        if (!instruction_valide(instr, cfg)) {
            liberer_carte(&carte_joueur);
            return -1; // instruction invalide
        }

        // trouver l'indice de l'instruction dans la config
        int idx_instr = -1;
        for (int j = 0; j < cfg->nb_ordres; j++) {
            if (strcmp(cfg->ordres[j], instr) == 0) {
                idx_instr = j;
                break;
            }
        }
        appliquer_instruction(&carte_joueur, idx_instr, cfg);
    }

    // Comparer cartes finales
    int ok = 1;
    if (carte_joueur.nb_bleu != arrivee_attendue->nb_bleu ||
        carte_joueur.nb_rouge != arrivee_attendue->nb_rouge)
        ok = 0;
    else {
        for (int i = 0; i < carte_joueur.nb_bleu; i++)
            if (carte_joueur.bleu[i] != arrivee_attendue->bleu[i]) ok = 0;
        for (int i = 0; i < carte_joueur.nb_rouge; i++)
            if (carte_joueur.rouge[i] != arrivee_attendue->rouge[i]) ok = 0;
    }

    liberer_carte(&carte_joueur);
    return ok;
}

// Une partie complète
void partie(Joueur* joueurs, int nb_joueurs, const Config* cfg) {
    Carte depart, arrivee;
    Sequence seq_ref = generer_seq(cfg);

    generer_carteinit(&depart, cfg);
    generer_cartefin(&depart, &seq_ref, &arrivee, cfg);

    afficher_cartes(&depart, &arrivee, cfg);

    // Tous les joueurs peuvent jouer
    for (int i = 0; i < nb_joueurs; i++)
        joueurs[i].peut_jouer = 1;

    char saisie[MAX_SAISIE];
    int tour_fini = 0;

    while (!tour_fini) {
        for (int i = 0; i < nb_joueurs; i++) {
            if (!joueurs[i].peut_jouer) continue;

            printf("> ");
            fgets(saisie, sizeof(saisie), stdin);
            size_t len = strlen(saisie);
            if (len > 0 && saisie[len - 1] == '\n') saisie[len - 1] = '\0';
            if (strcmp(saisie, "exit") == 0 || strcmp(saisie, "quit") == 0) {
                afficher_scores(joueurs, nb_joueurs);
                printf("Fin du jeu. Merci d'avoir joué !\n");
                exit(0);
            }


            char nom[MAX_NOM_JOUEUR];
            char sequence[MAX_SAISIE];

            if (!parser_saisie(saisie, nom, sequence)) {
                printf("Saisie invalide\n");
                continue;
            }

            int idx = trouver_joueur(joueurs, nb_joueurs, nom);
            if (idx == -1) {
                printf("Joueur inconnu\n");
                continue;
            }

            if (!joueurs[idx].peut_jouer) {
                printf("%s ne peut pas jouer\n", joueurs[idx].nom);
                continue;
            }

            int res = verifier_carte_joueur(sequence, &depart, &arrivee, cfg);
            if (res == -1) {
                printf("L'ordre %s n'existe pas\n", sequence);
                continue;
            }
            else if (res == 0) {
                printf("La sequence ne conduit pas a la situation attendue -- %s ne peut plus jouer durant ce tour\n",
                    joueurs[idx].nom);
                joueurs[idx].peut_jouer = 0;
                int seul = joueur_seul_actif(joueurs, nb_joueurs);
                if (seul != -1) {
                    printf("%s gagne un point car lui seul peut encore jouer durant ce tour\n", joueurs[seul].nom);
                    joueurs[seul].score++;
                    tour_fini = 1;
                    break;
                }
            }
            else {
                printf("%s gagne un point\n", joueurs[idx].nom);
                joueurs[idx].score++;
                tour_fini = 1;
                break;
            }
        }

        if (nb_joueurs_actifs(joueurs, nb_joueurs) == 0)
            tour_fini = 1;
    }

    afficher_scores(joueurs, nb_joueurs);
    liberer_carte(&depart);
    liberer_carte(&arrivee);
    liberer_seq(&seq_ref);
}

// Fonction principale de lancement
void lancer_jeu(int argc, char* argv[], const char * config_file) {
    Config cfg;
    assert(charger_config("crazy.cfg", &cfg));
    lancer_tests(&cfg);

    if (argc < 3) {
        printf("Erreur: au moins 2 joueurs requis\n");
        return;
    }

    // 1. Charger config
    if (!charger_config("crazy.cfg", &cfg)) {
        printf("Erreur : impossible de charger le fichier crazy.cfg\n");
        return;
    }

    int nb_joueurs = argc - 1;
    Joueur* joueurs = creer_joueurs(nb_joueurs, &argv[1]);

    afficher_ordres_explication(&cfg);


    int nb_parties = factorielle(cfg.nb_animaux);
    for (int i = 0; i < nb_parties; i++)
        partie(joueurs, nb_joueurs, &cfg);

    liberer_joueurs(joueurs, nb_joueurs);
}

void lancer_tests(Config* cfg) {
    testConfig();
    testCarteInit(cfg);
    testInstructionKI(cfg);
    testCarteFinale(cfg);
}
