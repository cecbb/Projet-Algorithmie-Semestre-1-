#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "boisson.h"

/*
 MODULE 2 : BOISSONS
 Responsable : Celia BONUCCI

 Ce module permet de :
 - Initialiser les boissons
 - Afficher le menu
 - Verifier la disponibilite
 - Connaitre le prix
 - Servir une boisson
 - Approvisionner les stocks
 - Afficher les stocks
 - Signaler les ruptures de stock
 - Faciliter l'ajout de nouvelles boissons
*/

/* Seuil a partir duquel une alerte est affichee */
#define SEUIL_ALERTE 3

/* Capacite maximale du stock pour chaque boisson */
#define STOCK_MAX 50


/* FONCTION 1 : Initialisation des boissons */

void boissons_init(Boisson catalogue[])
{
    /*
     Les noms et les prix sont regroupes dans
     des tableaux pour faciliter les modifications.
    */

    const char *noms[NB_BOISSONS] = {
        "Cappuccino",
        "Expresso",
        "Chocolat",
        "The citron",
        "Potage"
    };

    const int prix[NB_BOISSONS] = {
        80, 70, 120, 110, 180
    };

    for (int i = 0; i < NB_BOISSONS; i++)
    {
        strcpy(catalogue[i].nom, noms[i]);
        catalogue[i].prix = prix[i];
        catalogue[i].stock = 0;
    }
}


/* FONCTION 2 : Affichage du menu */

void boissons_afficher_menu(Boisson catalogue[])
{
    printf("\n===== MENU DES BOISSONS =====\n");

    for (int i = 0; i < NB_BOISSONS; i++)
    {
        printf("%d. %s - %d centimes",
               i + 1,
               catalogue[i].nom,
               catalogue[i].prix);

        if (catalogue[i].stock == 0)
        {
            printf(" [RUPTURE DE STOCK]");
        }
        else if (catalogue[i].stock <= SEUIL_ALERTE)
        {
            printf(" [STOCK FAIBLE]");
        }

        printf("\n");
    }
}


/* FONCTION 3 : Verification de la disponibilite */

int boissons_disponible(Boisson catalogue[], int indice)
{
    /* Verifie si l'indice est valide */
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
    if (indice < 0 || indice >= NB_BOISSONS)
    {
        return -1;
    }

    return catalogue[indice].prix;
}


/* FONCTION 5 : Distribution d'une boisson */

int boissons_servir(Boisson catalogue[], int indice)
{
    /* Verifie si l'indice est valide */
    if (indice < 0 || indice >= NB_BOISSONS)
    {
        return 0;
    }

    /* Verifie si la boisson est disponible */
    if (boissons_disponible(catalogue, indice) == 0)
    {
        printf("ALERTE : %s est en rupture de stock !\n",
               catalogue[indice].nom);

        return 0;
    }

    /* Retire une unite du stock */
    catalogue[indice].stock--;

    /* Alerte lorsque le stock devient nul */
    if (catalogue[indice].stock == 0)
    {
        printf("ALERTE : Rupture de stock pour %s !\n",
               catalogue[indice].nom);
    }

    /* Alerte lorsque le stock devient faible */
    else if (catalogue[indice].stock <= SEUIL_ALERTE)
    {
        printf("ATTENTION : Stock faible pour %s (%d restants)\n",
               catalogue[indice].nom,
               catalogue[indice].stock);
    }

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

    /* Refuse les quantites negatives ou nulles */
    if (quantite <= 0)
    {
        printf("Erreur : quantite invalide.\n");
        return 0;
    }

    /* Verifie que le stock actuel est coherent */
    if (catalogue[indice].stock < 0 ||
        catalogue[indice].stock > STOCK_MAX)
    {
        return 0;
    }

    /* Verifie que la capacite maximale n'est pas depassee */
    if (quantite > STOCK_MAX - catalogue[indice].stock)
    {
        printf("Erreur : capacite maximale depassee.\n");

        printf("Vous pouvez ajouter au maximum %d boissons.\n",
               STOCK_MAX - catalogue[indice].stock);

        return 0;
    }

    /* Ajoute les boissons au stock */
    catalogue[indice].stock += quantite;

    printf("Reapprovisionnement effectue : %s\n",
           catalogue[indice].nom);

    printf("Nouveau stock : %d\n",
           catalogue[indice].stock);

    return 1;
}


/* FONCTION 7 : Affichage des stocks */

void boissons_afficher_stocks(Boisson catalogue[])
{
    printf("\n===== STOCKS DES BOISSONS =====\n");

    for (int i = 0; i < NB_BOISSONS; i++)
    {
        printf("%d. %s : %d en stock",
               i + 1,
               catalogue[i].nom,
               catalogue[i].stock);

        if (catalogue[i].stock == 0)
        {
            printf(" [RUPTURE]");
        }
        else if (catalogue[i].stock <= SEUIL_ALERTE)
        {
            printf(" [A REAPPROVISIONNER]");
        }

        printf("\n");
    }
}