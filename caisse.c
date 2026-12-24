#include <stdio.h>
#include "caisse.h"

// Recherche une combinaison de pieces permettant de rendre le montant exact.
static int chercherMonnaie(const Caisse *caisse, int valeurs[], int utilisees[], int i, int reste)
{
    int nb;
    int max;

    if (reste ==0)
        return 1; // Monnaie exacte trouvée
    
    if (i == NB_PIECES)
        return 0; // Toutes les pièces ont été testées
    max = reste / valeurs[i];
    
    if (max > caisse->pieces[i])
        max = caisse->pieces[i]; // Limiter le nombre de pièces utilisées à celles disponibles dans la caisse

    for (nb = max; nb >= 0; nb--)
    {
        utilisees[i] = nb;
        if (chercherMonnaie(caisse, valeurs, utilisees, i + 1, reste - nb * valeurs[i]))
        {
            return 1; // Monnaie exacte trouvée
        }
    }
    utilisees[i] = 0; // Réinitialiser le nombre de pièces utilisées pour cette valeur
    return 0; // Aucune combinaison trouvée
}


void initCaisse(Caisse *caisse)
{
    int i;

    for (i = 0; i < NB_PIECES; i++) 
    {
        caisse->pieces[i] = 0;
        caisse->paiement[i] = 0; // Initialise les quantités de pièces insérées à 0.
    }
}


int encaisser(Caisse *caisse, int montant)
{
    int valeurs[NB_PIECES] = {200, 100, 50, 20, 10, 5}; // Valeurs des pièces en centimes
    int i;


    for (i = 0; i < NB_PIECES; i++)
    {
        if (montant == valeurs[i])
        {
            caisse->pieces[i]++;
            caisse->paiement[i]++; // Enregistre la pièce insérée pour le paiement.
            return 1; // Pièce acceptée
        }
    }
    return 0; // Pièce non acceptée
}


// Recherche une combinaison exact de pieces pour rendre la monnaie.
// La caisse n'est pas modifiée si la monnaie exacte ne peut pas être rendue.
int rendreMonnaie(Caisse *caisse, int montant)
{
    int valeurs[NB_PIECES] = {200, 100, 50, 20, 10, 5};
    int utilisees[NB_PIECES] = {0}; // Tableau qui stocke le nombre de pieces utilisees pour chaque valeur.
    int i;

    if (montant < 0)
    {
        return 0; // Montant négatif, impossible de rendre la monnaie
    }
    if (!chercherMonnaie(caisse, valeurs, utilisees, 0, montant))
    {
        return 0; // Monnaie exacte impossible à rendre
    }
    for (i = 0; i < NB_PIECES; i++)
    {
        caisse->pieces[i] -= utilisees[i]; // Retirer les pièces utilisées de la caisse
    }
    return 1; // Monnaie rendue avec succès
}


void afficherCaisse(const Caisse *caisse)
{
    int valeurs[NB_PIECES] = {200, 100, 50, 20, 10, 5}; // Valeurs des pièces en centimes
    int i;
    int total = 0;

    printf("Etat de la caisse :\n");

    for (i = 0; i < NB_PIECES; i++)
    {
        printf("%d centimes : %d pièces\n", valeurs[i], caisse->pieces[i]);
        total = total + (valeurs[i] * caisse->pieces[i]);
    }
    printf("Total : %d centimes\n", total);
}


void rembourser(Caisse *caisse, int montant)
{
    int i;
    (void)montant;

    for (i = 0; i < NB_PIECES; i++)
    {
        caisse->pieces[i] -= caisse->paiement[i]; // Retirer les pièces insérées pour le paiement
        caisse->paiement[i] = 0; // Réinitialiser les quantités de pièces insérées pour le paiement
    }
}


void validerPaiement(Caisse *caisse)
{
    int i;

    for (i = 0; i < NB_PIECES; i++)
    {
        caisse->paiement[i] = 0; // Réinitialiser les quantités de pièces insérées pour le paiement après validation
    }
}
