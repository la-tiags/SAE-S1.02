#pragma once

#include "config.h"

typedef struct {
    int* bleu;
    int nb_bleu;
    int* rouge;
    int nb_rouge;
} Carte;

typedef struct {
    int* seq; // indices des instructions dans cfg->ordres
    int taille;
} Sequence;

void Ki(Carte* c);
void Lo(Carte* c);
void So(Carte* c);
void Ni(Carte* c);
void Ma(Carte* c);

void appliquer_instruction(Carte* c, int indice_instr, const Config* cfg);

Sequence generer_seq(const Config* cfg);
void liberer_seq(Sequence* seq);

void generer_carteinit(Carte* c, const Config* cfg);
void generer_cartefin(const Carte* c_dep, const Sequence* seq, Carte* c_fin, const Config* cfg);

void afficher_cartes(const Carte* depart, const Carte* arrivee, const Config* cfg);
void liberer_carte(Carte* c);
void testCarteInit(const Config* cfg);
void testCarteFinale(const Config* cfg);

void testInstructionKI(const Config* cfg);
