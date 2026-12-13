#include "core.hpp"

void crealScr(void) {

    printf("\x1b[2J");
    printf("\x1b[H");
}


int genNumber(int max) {

    srand(time(NULL));

    return rand() % max;
}

