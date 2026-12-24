#include <stdio.h>
#include "caisse.h"

int main(void)
{
    Caisse caisse;
    initCaisse(&caisse);

    caisse.pieces[2] = 1; // Ajouter une pièce de 50 centimes
    caisse.pieces[3] = 3; // Ajouter trois pièces de 20 centimes

    printf("Avant :\n");
    afficherCaisse(&caisse);

    printf("\nResultat : %d\n", rendreMonnaie(&caisse, 60)); // Rendre 60 centimes

    printf("\nApres :\n");
    afficherCaisse(&caisse);

    return 0;
}