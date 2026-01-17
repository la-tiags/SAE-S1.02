#pragma once

#include "config.h"

/**
 * @struct Carte
 * @brief Représente une carte composée de deux groupes d’animaux.
 *
 * Les animaux sont identifiés par leur indice dans cfg->animaux.
 */
typedef struct {
    int* bleu;      /**< Tableau dynamique des animaux bleus */
    int nb_bleu;    /**< Nombre d’animaux bleus */
    int* rouge;     /**< Tableau dynamique des animaux rouges */
    int nb_rouge;   /**< Nombre d’animaux rouges */
} Carte;

/**
 * @struct Sequence
 * @brief Représente une séquence d’instructions.
 *
 * Chaque valeur du tableau correspond à l’indice d’un ordre dans cfg->ordres.
 */
typedef struct {
    int* seq;     /**< Tableau dynamique des instructions */
    int taille;   /**< Taille de la séquence */
} Sequence;

    //Instructions élémentaires

   /**
    * @brief Déplace le dernier animal bleu vers les rouges.
    *
    * @param c Carte à modifier
    */
void Ki(Carte* c);

/**
 * @brief Déplace le dernier animal rouge vers les bleus.
 *
 * @param c Carte à modifier
 */
void Lo(Carte* c);

/**
 * @brief Échange les derniers animaux bleu et rouge.
 *
 * @param c Carte à modifier
 */
void So(Carte* c);

/**
 * @brief Échange le premier et le dernier animal bleu.
 *
 * @param c Carte à modifier
 */
void Ni(Carte* c);

/**
 * @brief Échange le premier et le dernier animal rouge.
 *
 * @param c Carte à modifier
 */
void Ma(Carte* c);

/**
 * @brief Applique une instruction à la carte.
 *
 * L’instruction est choisie à partir de son indice dans cfg->ordres.
 *
 * @param c Carte à modifier
 * @param indice_instr Indice de l’instruction dans cfg->ordres
 * @param cfg Configuration contenant les ordres
 */
void appliquer_instruction(Carte* c, int indice_instr, const Config* cfg);


// Gestion des séquences

   /**
    * @brief Génère une séquence d’instructions aléatoire.
    *
    * @param cfg Configuration contenant les ordres possibles
    * @return Séquence générée
    */
Sequence generer_seq(const Config* cfg);

/**
 * @brief Libère la mémoire associée à une séquence.
 *
 * @param seq Séquence à libérer
 */
void liberer_seq(Sequence* seq);

      //Gestion des cartes

   /**
    * @brief Génère une carte initiale aléatoire.
    *
    * @param c Carte à initialiser
    * @param cfg Configuration contenant les animaux
    */
void generer_carteinit(Carte* c, const Config* cfg);

/**
 * @brief Génère la carte finale après application d’une séquence.
 *
 * @param c_dep Carte de départ
 * @param seq Séquence d’instructions à appliquer
 * @param c_fin Carte finale générée
 * @param cfg Configuration contenant les ordres
 */
void generer_cartefin(const Carte* c_dep, const Sequence* seq, Carte* c_fin, const Config* cfg);

/**
 * @brief Affiche la carte de départ et la carte finale.
 *
 * @param depart Carte initiale
 * @param arrivee Carte finale
 * @param cfg Configuration contenant les noms des animaux
 */
void afficher_cartes(const Carte* depart, const Carte* arrivee, const Config* cfg);

/**
 * @brief Libère la mémoire associée à une carte.
 *
 * @param c Carte à libérer
 */
void liberer_carte(Carte* c);

  // Tests unitaires

   /**
    * @brief Test la génération de la carte initiale.
    *
    * @param cfg Configuration utilisée pour le test
    */
void testCarteInit(const Config* cfg);

/**
 * @brief Test la génération de la carte finale.
 *
 * @param cfg Configuration utilisée pour le test
 */
void testCarteFinale(const Config* cfg);

/**
 * @brief Test l’instruction KI.
 *
 * @param cfg Configuration utilisée pour le test
 */
void testInstructionKI(const Config* cfg);
