/**
 * @file carte.h
 * @brief Gestion des cartes, des instructions et des séquences du jeu.
 *
 * Ce module fournit les structures et fonctions nécessaires à la
 * manipulation des cartes (bleu/rouge), à l’application des instructions
 * et à la génération des séquences.
 *
 * @author Karmadi Joaquim
 * @date 2026
 */
#include "carte.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>




 /**
  * @brief Instruction KI.
  *
  * Déplace le dernier animal du groupe bleu vers le groupe rouge.
  * Si le groupe bleu est vide, aucune action n’est effectuée.
  *
  * @param c Carte à modifier
  */
void Ki(Carte* c) {
    if (c->nb_bleu == 0) return;
    int a = c->bleu[c->nb_bleu - 1];
    c->nb_bleu--;
    c->bleu = realloc(c->bleu, c->nb_bleu * sizeof(int));
    c->rouge = realloc(c->rouge, (c->nb_rouge + 1) * sizeof(int));
    c->rouge[c->nb_rouge] = a;
    c->nb_rouge++;
}


/**
 * @brief Instruction LO.
 *
 * Déplace le dernier animal du groupe rouge vers le groupe bleu.
 * Si le groupe rouge est vide, aucune action n’est effectuée.
 *
 * @param c Carte à modifier
 */
void Lo(Carte* c) {
    if (c->nb_rouge == 0) return;
    int a = c->rouge[c->nb_rouge - 1];
    c->nb_rouge--;
    c->rouge = realloc(c->rouge, c->nb_rouge * sizeof(int));
    c->bleu = realloc(c->bleu, (c->nb_bleu + 1) * sizeof(int));
    c->bleu[c->nb_bleu] = a;
    c->nb_bleu++;
}

/**
 * @brief Instruction SO.
 *
 * Échange les derniers animaux des groupes bleu et rouge.
 * L’instruction est ignorée si l’un des groupes est vide.
 *
 * @param c Carte à modifier
 */
void So(Carte* c) {
    if (c->nb_bleu == 0 || c->nb_rouge == 0) return;
    int tmp = c->bleu[c->nb_bleu - 1];
    c->bleu[c->nb_bleu - 1] = c->rouge[c->nb_rouge - 1];
    c->rouge[c->nb_rouge - 1] = tmp;
}


/**
 * @brief Instruction NI.
 *
 * Échange le premier et le dernier animal du groupe bleu.
 * L’instruction est ignorée si le groupe contient moins de deux animaux.
 *
 * @param c Carte à modifier
 */
void Ni(Carte* c) {
    if (c->nb_bleu <= 1) return;
    int tmp = c->bleu[c->nb_bleu - 1];
    c->bleu[c->nb_bleu - 1] = c->bleu[0];
    c->bleu[0] = tmp;
}



/**
 * @brief Instruction MA.
 *
 * Échange le premier et le dernier animal du groupe rouge.
 * L’instruction est ignorée si le groupe contient moins de deux animaux.
 *
 * @param c Carte à modifier
 */
void Ma(Carte* c) {
    if (c->nb_rouge <= 1) return;
    int tmp = c->rouge[c->nb_rouge - 1];
    c->rouge[c->nb_rouge - 1] = c->rouge[0];
    c->rouge[0] = tmp;
}


/**
 * @brief Applique une instruction à une carte.
 *
 * L’instruction est identifiée par son indice dans le tableau
 * cfg->ordres et appliquée à la carte fournie.
 *
 * @param c Carte à modifier
 * @param indice_instr Indice de l’instruction dans cfg->ordres
 * @param cfg Configuration du jeu
 */
void appliquer_instruction(Carte* c, int indice_instr, const Config* cfg) {
    const char* ordre = cfg->ordres[indice_instr];
    if (strcmp(ordre, "KI") == 0) Ki(c);
    else if (strcmp(ordre, "LO") == 0) Lo(c);
    else if (strcmp(ordre, "SO") == 0) So(c);
    else if (strcmp(ordre, "NI") == 0) Ni(c);
    else if (strcmp(ordre, "MA") == 0) Ma(c);
}


/**
 * @brief Génère une séquence d’instructions aléatoire.
 *
 * La taille de la séquence dépend du nombre d’animaux présents
 * dans la configuration.
 *
 * @param cfg Configuration du jeu
 * @return Séquence générée dynamiquement
 */
Sequence generer_seq(const Config* cfg) {
    Sequence seq;
    int min = cfg->nb_animaux;        // difficulté liée au nb d’animaux
    int max = cfg->nb_animaux * 2;

    seq.taille = min + rand() % (max - min + 1);

    seq.seq = malloc(seq.taille * sizeof(int));
    if (!seq.seq) { perror("malloc"); exit(EXIT_FAILURE); }

    for (int i = 0; i < seq.taille; ++i)
        seq.seq[i] = rand() % cfg->nb_ordres;
    return seq;
}


/**
 * @brief Libère la mémoire associée à une séquence.
 *
 * @param seq Séquence à libérer
 */
void liberer_seq(Sequence* seq) {
    free(seq->seq);
    seq->seq = NULL;
    seq->taille = 0;
}


/**
 * @brief Vérifie si un animal est déjà présent dans un tableau.
 *
 * @param animal_id Identifiant de l’animal
 * @param tab Tableau d’animaux
 * @param taille Taille du tableau
 * @return 1 si l’animal est présent, 0 sinon
 */
int animal_deja_present(int animal_id, const int* tab, int taille) {
    for (int i = 0; i < taille; ++i)
        if (tab[i] == animal_id) return 1;
    return 0;
}


/**
 * @brief Génère une carte initiale aléatoire.
 *
 * Répartit les animaux entre les groupes bleu et rouge
 * sans doublons.
 *
 * @param c Carte à initialiser
 * @param cfg Configuration du jeu
 */
void generer_carteinit(Carte* c, const Config* cfg) {
    c->nb_bleu = 1 + rand() % (cfg->nb_animaux - 1);
    c->nb_rouge = cfg->nb_animaux - c->nb_bleu;

    c->bleu = malloc(c->nb_bleu * sizeof(int));
    c->rouge = malloc(c->nb_rouge * sizeof(int));

    for (int i = 0; i < c->nb_bleu; ++i) {
        int a;
        do { a = rand() % cfg->nb_animaux; } while (animal_deja_present(a, c->bleu, i));
        c->bleu[i] = a;
    }
    for (int i = 0; i < c->nb_rouge; ++i) {
        int a;
        do {
            a = rand() % cfg->nb_animaux;
        } while (animal_deja_present(a, c->bleu, c->nb_bleu) || animal_deja_present(a, c->rouge, i));
        c->rouge[i] = a;
    }
}

/**
 * @brief Génère la carte finale à partir d’une carte de départ.
 *
 * La carte finale est obtenue en copiant la carte de départ
 * puis en appliquant la séquence d’instructions.
 *
 * @param c_dep Carte de départ
 * @param seq Séquence d’instructions
 * @param c_fin Carte finale générée
 * @param cfg Configuration du jeu
 */
void generer_cartefin(const Carte* c_dep, const Sequence* seq, Carte* c_fin, const Config* cfg) {
    c_fin->nb_bleu = c_dep->nb_bleu;
    c_fin->nb_rouge = c_dep->nb_rouge;
    c_fin->bleu = malloc(c_fin->nb_bleu * sizeof(int));
    c_fin->rouge = malloc(c_fin->nb_rouge * sizeof(int));
    memcpy(c_fin->bleu, c_dep->bleu, c_fin->nb_bleu * sizeof(int));
    memcpy(c_fin->rouge, c_dep->rouge, c_fin->nb_rouge * sizeof(int));

    for (int i = 0; i < seq->taille; ++i)
        appliquer_instruction(c_fin, seq->seq[i], cfg);
}



/**
 * @brief Convertit un identifiant d’animal en chaîne de caractères.
 *
 * @param animal_id Identifiant de l’animal
 * @param cfg Configuration contenant les noms des animaux
 * @return Nom de l’animal ou "INCONNU" si invalide
 */
const char* animal_to_string(int animal_id, const Config* cfg) {
    if (animal_id >= 0 && animal_id < cfg->nb_animaux) return cfg->animaux[animal_id];
    return "INCONNU";
}

/**
 * @brief Affiche les cartes de départ et d’arrivée.
 *
 * Les cartes sont affichées sous forme de colonnes
 * représentant les groupes bleu et rouge.
 *
 * @param depart Carte initiale
 * @param arrivee Carte finale
 * @param cfg Configuration du jeu
 */
void afficher_cartes(const Carte* depart, const Carte* arrivee, const Config* cfg)
{
    int h_max = cfg->nb_animaux;

    int lab = 4, lar = 5, lob = 4, lor = 5;

    /* Largeur ACTUEL BLEU */
    for (int i = 0; i < depart->nb_bleu; i++) {
        int len = strlen(cfg->animaux[depart->bleu[i]]);
        if (len > lab) lab = len;
    }

    /* ACTUEL ROUGE */
    for (int i = 0; i < depart->nb_rouge; i++) {
        int len = strlen(cfg->animaux[depart->rouge[i]]);
        if (len > lar) lar = len;
    }

    /* OBJECTIF BLEU */
    for (int i = 0; i < arrivee->nb_bleu; i++) {
        int len = strlen(cfg->animaux[arrivee->bleu[i]]);
        if (len > lob) lob = len;
    }

    /* OBJECTIF ROUGE */
    for (int i = 0; i < arrivee->nb_rouge; i++) {
        int len = strlen(cfg->animaux[arrivee->rouge[i]]);
        if (len > lor) lor = len;
    }

    lab += 2; lar += 2; lob += 2; lor += 2;

    printf("\n");

    /* AFFICHAGE DES ANIMAUX (du haut vers le bas) */
    for (int h = h_max - 1; h >= 0; h--) {

        /* ACTUEL BLEU */
        if (h < depart->nb_bleu)
            printf("%-*s", lab, cfg->animaux[depart->bleu[h]]);
        else
            printf("%-*s", lab, "");

        /* ACTUEL ROUGE */
        if (h < depart->nb_rouge)
            printf("%-*s", lar, cfg->animaux[depart->rouge[h]]);
        else
            printf("%-*s", lar, "");

        printf("     ");

        /* OBJECTIF BLEU */
        if (h < arrivee->nb_bleu)
            printf("%-*s", lob, cfg->animaux[arrivee->bleu[h]]);
        else
            printf("%-*s", lob, "");

        /* OBJECTIF ROUGE */
        if (h < arrivee->nb_rouge)
            printf("%-*s", lor, cfg->animaux[arrivee->rouge[h]]);
        else
            printf("%-*s", lor, "");

        printf("\n");
    }

    /* PODIUMS */
    printf("%-*s%-*s==>  %-*s%-*s\n",
        lab, "----",
        lar, "-----",
        lob, "----",
        lor, "-----");

    printf("%-*s%-*s     %-*s%-*s\n\n",
        lab, "BLEU",
        lar, "ROUGE",
        lob, "BLEU",
        lor, "ROUGE");
}



/**
 * @brief Libère la mémoire associée à une carte.
 *
 * @param c Carte à libérer
 */
void liberer_carte(Carte* c) {
    free(c->bleu);
    free(c->rouge);
    c->bleu = NULL;
    c->rouge = NULL;
    c->nb_bleu = 0;
    c->nb_rouge = 0;
}



/**
 * @brief Test unitaire de la génération de la carte initiale.
 *
 * @param cfg Configuration utilisée pour le test
 */
void testCarteInit(const Config* cfg) {
    Carte c;
    generer_carteinit(&c, cfg);

    assert(c.nb_bleu + c.nb_rouge == cfg->nb_animaux);
    assert(c.nb_bleu > 0);

    liberer_carte(&c);
}


/**
 * @brief Test unitaire de la génération de la carte finale.
 *
 * @param cfg Configuration utilisée pour le test
 */
void testCarteFinale(const Config* cfg) {
    Carte depart, arrivee;
    Sequence seq;

    generer_carteinit(&depart, cfg);
    seq = generer_seq(cfg);
    generer_cartefin(&depart, &seq, &arrivee, cfg);

    assert(depart.nb_bleu + depart.nb_rouge ==
        arrivee.nb_bleu + arrivee.nb_rouge);

    liberer_carte(&depart);
    liberer_carte(&arrivee);
    liberer_seq(&seq);
}


/**
 * @brief Test unitaire de l’instruction KI.
 *
 * Vérifie le déplacement correct d’un animal du groupe bleu
 * vers le groupe rouge.
 *
 * @param cfg Configuration utilisée pour le test
 */
void testInstructionKI(const Config* cfg) {
    Carte c;

    c.nb_bleu = 1;
    c.nb_rouge = 0;
    c.bleu = malloc(sizeof(int));
    c.rouge = NULL;
    c.bleu[0] = 0;

    for (int i = 0; i < cfg->nb_ordres; i++) {
        if (strcmp(cfg->ordres[i], "KI") == 0) {
            appliquer_instruction(&c, i, cfg);
            assert(c.nb_bleu == 0);
            assert(c.nb_rouge == 1);
        }
    }

    liberer_carte(&c);
} 