#include <stdio.h>
#include <string.h>
#include "boisson.h"
void boissons_init(Boisson catalogue[])
{
    /* Boisson 1 : Café */
    strcpy(catalogue[0].nom, "Café");
    catalogue[0].prix = 80;
    catalogue[0].stock = 0;

    /* Boisson 2 : Chocolat chaud */
    strcpy(catalogue[1].nom, "Chocolat chaud");
    catalogue[1].prix = 100;
    catalogue[1].stock = 0;

    /* Boisson 3 : Thé */
    strcpy(catalogue[2].nom, "Thé");
    catalogue[2].prix = 70;
    catalogue[2].stock = 0;

    /* Boisson 4 : Cappuccino */
    strcpy(catalogue[3].nom, "Cappuccino");
    catalogue[3].prix = 120;
    catalogue[3].stock = 0;

    /* Boisson 5 : Café au lait */
    strcpy(catalogue[4].nom, "Café au lait");
    catalogue[4].prix = 90;
    catalogue[4].stock = 0;
}
void boissons_afficher_menu(Boisson catalogue[])
{
    int i;

    printf("\n===== MENU DES BOISSONS =====\n");

    for (i = 0; i < NB_BOISSONS; i++)
    {
        if (catalogue[i].stock > 0)
        {
            printf("%d. %s - %d centimes\n",
                   i + 1,
                   catalogue[i].nom,
                   catalogue[i].prix);
        }
    }
}
int boissons_disponible(Boisson catalogue[], int indice)
{
    /* Vérifie que l'indice est valide */
    if (indice < 0 || indice >= NB_BOISSONS)
    {
        return 0;
    }

    /* Vérifie si la boisson est en stock */
    if (catalogue[indice].stock > 0)
    {
        return 1;
    }

    return 0;
}