#ifndef CAISSE_H
#define CAISSE_H

#define NB_PIECES 6

typedef struct {
    int pieces[NB_PIECES];
    int paiement[NB_PIECES]; // Quantités de pièces insérées par le client pour le paiement
} Caisse;

void initCaisse(Caisse *caisse);
// Initialise la caisse en mettant toutes les quantités de pièces à 0.

int encaisser(Caisse *caisse, int montant);
// Vérifie si la pièce insérée est acceptée et l'ajoute à la caisse si c'est le cas.
// Renvoie 1 si la pièce est acceptée, 0 sinon.

int rendreMonnaie(Caisse *caisse, int montant);
// Cherche une combinaison de pièces pour rendre le montant exact.
// Essaie différentes combinaisons si nécessaire.
// Retire les pièces de la caisse uniquement si le rendu est réussi.
// Retourne 1 si le rendu est possible, 0 sinon.

void rembourser(Caisse *caisse, int montant);
// Rembourse le client si la vente ne peut pas être effectuée.
// Doit restituer le paiement du client en cas d'annulation.

void afficherCaisse(const Caisse *caisse);
// Affiche les quantités de chaque type de pièce présentes dans la caisse.
// Calcule et afficge également le montant total en centimes.

void validerPaiement(Caisse *caisse);
// Valide le paiement du client en transférant les pièces insérées dans la caisse.

#endif // CAISSE_H