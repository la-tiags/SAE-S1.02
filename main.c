#include "jeu.h"
#include <stdlib.h>
#include <time.h>

int main(int argc, char* argv[]) {
    srand((unsigned int)time(NULL));
    const char* config_file = "crazy.cfg";
    if (argc > 1) config_file = argv[1]; // permet de passer un fichier différent
    lancer_jeu(argc, argv, config_file);
    return 0;
}

