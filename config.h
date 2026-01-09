#pragma once

#define MAX_ANIMAUX 20
#define MAX_ORDRES 5
#define MAX_NOM 20

typedef struct {
    int nb_animaux;
    char animaux[MAX_ANIMAUX][MAX_NOM];

    int nb_ordres;
    char ordres[MAX_ORDRES][3]; // KI, LO, MA, etc.
} Config;

// Lit le fichier config.txt et remplit cfg
 int charger_config(const char* nom_fichier, Config* cfg);
 void testConfig();
