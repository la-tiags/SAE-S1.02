#include "carte.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>


void Ki(Carte* c) {
    if (c->nb_bleu == 0) return;
    int a = c->bleu[c->nb_bleu - 1];
    c->nb_bleu--;
    c->bleu = realloc(c->bleu, c->nb_bleu * sizeof(int));
    c->rouge = realloc(c->rouge, (c->nb_rouge + 1) * sizeof(int));
    c->rouge[c->nb_rouge] = a;
    c->nb_rouge++;
}

void Lo(Carte* c) {
    if (c->nb_rouge == 0) return;
    int a = c->rouge[c->nb_rouge - 1];
    c->nb_rouge--;
    c->rouge = realloc(c->rouge, c->nb_rouge * sizeof(int));
    c->bleu = realloc(c->bleu, (c->nb_bleu + 1) * sizeof(int));
    c->bleu[c->nb_bleu] = a;
    c->nb_bleu++;
}

void So(Carte* c) {
    if (c->nb_bleu == 0 || c->nb_rouge == 0) return;
    int tmp = c->bleu[c->nb_bleu - 1];
    c->bleu[c->nb_bleu - 1] = c->rouge[c->nb_rouge - 1];
    c->rouge[c->nb_rouge - 1] = tmp;
}

void Ni(Carte* c) {
    if (c->nb_bleu <= 1) return;
    int tmp = c->bleu[c->nb_bleu - 1];
    c->bleu[c->nb_bleu - 1] = c->bleu[0];
    c->bleu[0] = tmp;
}

void Ma(Carte* c) {
    if (c->nb_rouge <= 1) return;
    int tmp = c->rouge[c->nb_rouge - 1];
    c->rouge[c->nb_rouge - 1] = c->rouge[0];
    c->rouge[0] = tmp;
}

void appliquer_instruction(Carte* c, int indice_instr, const Config* cfg) {
    const char* ordre = cfg->ordres[indice_instr];
    if (strcmp(ordre, "KI") == 0) Ki(c);
    else if (strcmp(ordre, "LO") == 0) Lo(c);
    else if (strcmp(ordre, "SO") == 0) So(c);
    else if (strcmp(ordre, "NI") == 0) Ni(c);
    else if (strcmp(ordre, "MA") == 0) Ma(c);
}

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

void liberer_seq(Sequence* seq) {
    free(seq->seq);
    seq->seq = NULL;
    seq->taille = 0;
}

int animal_deja_present(int animal_id, const int* tab, int taille) {
    for (int i = 0; i < taille; ++i)
        if (tab[i] == animal_id) return 1;
    return 0;
}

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

const char* animal_to_string(int animal_id, const Config* cfg) {
    if (animal_id >= 0 && animal_id < cfg->nb_animaux) return cfg->animaux[animal_id];
    return "INCONNU";
}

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


void liberer_carte(Carte* c) {
    free(c->bleu);
    free(c->rouge);
    c->bleu = NULL;
    c->rouge = NULL;
    c->nb_bleu = 0;
    c->nb_rouge = 0;
}


void testCarteInit(const Config* cfg) {
    Carte c;
    generer_carteinit(&c, cfg);

    assert(c.nb_bleu + c.nb_rouge == cfg->nb_animaux);
    assert(c.nb_bleu > 0);

    liberer_carte(&c);
}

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
