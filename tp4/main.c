#include <stdio.h>
#include <stdlib.h>
#include "tp4.h"


int main() {
    T_Arbre abr = NULL;
    abr = insererElement(abr, 10);
    abr = insererElement(abr, 5);
    abr = insererElement(abr, 12);
    abr = insererElement(abr, 14);
    abr = insererElement(abr, 20);
    abr = insererElement(abr, 11);
    abr = insererElement(abr, 16);
    abr = insererElement(abr, 18);

    return 0;
}