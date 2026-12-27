#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "boisson.h"

/* MODULE 2 : BOISSONS
   Responsable : Celia BONUCCI

   Ce module permet de :
   - Initialiser les boissons
   - Afficher le menu
   - Verifier la disponibilite
   - Connaitre le prix
   - Servir une boisson
   - Approvisionner les stocks
   - Afficher les stocks
*/


/* FONCTION 1 : Initialisation des boissons */

void boissons_init(Boisson catalogue[])
{
    /* Boisson 1 : Cappuccino */
    strcpy(catalogue[0].nom, "Cappuccino");
    catalogue[0].prix = 80;
    catalogue[0].stock = 0;

    /* Boisson 2 : Expresso */
    strcpy(catalogue[1].nom, "Expresso");
    catalogue[1].prix = 70;
    catalogue[1].stock = 0;

    /* Boisson 3 : Chocolat */
    strcpy(catalogue[2].nom, "Chocolat");
    catalogue[2].prix = 120;
    catalogue[2].stock = 0;

    /* Boisson 4 : The citron */
    strcpy(catalogue[3].nom, "Thé citron");
    catalogue[3].prix = 110;
    catalogue[3].stock = 0;

    /* Boisson 5 : Potage */
    strcpy(catalogue[4].nom, "Potage");
    catalogue[4].prix = 180;
    catalogue[4].stock = 0;
}


/* FONCTION 2 : Affichage du menu */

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


/* FONCTION 3 : Verification de la disponibilite */

int boissons_disponible(Boisson catalogue[], int indice)
{
    /* Verifie si l'indice existe */
    if (indice < 0 || indice >= NB_BOISSONS)
    {
        return 0;
    }

    /* Verifie si la boisson est en stock */
    if (catalogue[indice].stock > 0)
    {
        return 1;
    }

    return 0;
}


/* FONCTION 4 : Recuperation du prix */

int boissons_prix(Boisson catalogue[], int indice)
{
    /* Verifie si l'indice est valide */
    if (indice < 0 || indice >= NB_BOISSONS)
    {
        return -1;
    }

    /* Renvoie le prix en centimes */
    return catalogue[indice].prix;
}


/* FONCTION 5 : Distribution d'une boisson */

int boissons_servir(Boisson catalogue[], int indice)
{
    /* Verifie si la boisson est disponible */
    if (boissons_disponible(catalogue, indice) == 0)
    {
        return 0;
    }

    /* Retire une boisson du stock */
    catalogue[indice].stock--;

    return 1;
}


/* FONCTION 6 : Approvisionnement des stocks */

int boissons_approvisionner(Boisson catalogue[],
                           int indice, int quantite)
{
    /* Verifie si l'indice est valide */
    if (indice < 0 || indice >= NB_BOISSONS)
    {
        return 0;
    }

    /* Verifie si la quantite est positive */
    if (quantite <= 0)
    {
        return 0;
    }

    /* Evite de depasser la capacite d'un entier */
    if (quantite > INT_MAX - catalogue[indice].stock)
    {
        return 0;
    }

    /* Ajoute les boissons au stock */
    catalogue[indice].stock += quantite;

    return 1;
}


/* FONCTION 7 : Affichage des stocks */

void boissons_afficher_stocks(Boisson catalogue[])
{
    int i;

    printf("\n===== STOCKS DES BOISSONS =====\n");

    for (i = 0; i < NB_BOISSONS; i++)
    {
        printf("%d. %s : %d en stock\n",
               i + 1,
               catalogue[i].nom,
               catalogue[i].stock);
    }
}
