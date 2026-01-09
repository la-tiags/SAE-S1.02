#include "config.h"
#include <stdio.h>
#include <string.h>
#include <assert.h>

#pragma warning (disable : 4996)

int charger_config(const char* nom_fichier, Config* cfg) {
    FILE* f = fopen(nom_fichier, "r");
    if (!f) return 0;

    char ligne[256];

    // Lire les animaux (1ère ligne)
    if (fgets(ligne, sizeof(ligne), f)) {
        cfg->nb_animaux = 0;
        char* token = strtok(ligne, " \n\r");
        while (token && cfg->nb_animaux < MAX_ANIMAUX) {
            strncpy(cfg->animaux[cfg->nb_animaux], token, MAX_NOM - 1);
            cfg->animaux[cfg->nb_animaux][MAX_NOM - 1] = '\0';
            cfg->nb_animaux++;
            token = strtok(NULL, " \n\r");
        }
    }

    // Lire les ordres (2ème ligne)
    if (fgets(ligne, sizeof(ligne), f)) {
        cfg->nb_ordres = 0;
        char* token = strtok(ligne, " \n\r");
        while (token && cfg->nb_ordres < MAX_ORDRES) {
            strncpy(cfg->ordres[cfg->nb_ordres], token, 2);
            cfg->ordres[cfg->nb_ordres][2] = '\0';
            cfg->nb_ordres++;
            token = strtok(NULL, " \n\r");
        }
    }

    fclose(f);
    return (cfg->nb_animaux > 0 && cfg->nb_ordres > 0);
}


void testConfig() {
    Config cfg;

    assert(charger_config("crazy.cfg", &cfg));

    assert(cfg.nb_animaux > 0);
    assert(cfg.nb_ordres > 0);

    for (int i = 0; i < cfg.nb_ordres; i++) {
        assert(strlen(cfg.ordres[i]) == 2);
    }
}
