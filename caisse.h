#ifndef CAISSE_H
#define CAISSE_H

#define NB_PIECES 6

typedef struct {
    int pieces[NB_PIECES];
} Caisse;

void initCaisse(Caisse *caisse);
// Initialise la caisse en mettant toutes les quantités de pièces à 0.

int encaisser(Caisse *caisse, int montant);
// Vérifie si la pièce insérée est acceptée et l'ajoute à la caisse si c'est le cas.
// Renvoie 1 si la pièce est acceptée, 0 sinon.

void rembourser(Caisse *caisse, int montant);
// Calcule la monnais à rendre avec les pièces disponibles.
// Utilise les plus grosses pièces en premier.
// Si la monnaie exacte ne peut pas être rendue, retire les pièces et retourne 1.
// Sinon, ne modifie pas la caisse et retourne 0.

void afficherCaisse(const Caisse *caisse);
// Affiche les quantités de chaque type de pièce présentes dans la caisse.
// Calcule et afficge également le montant total en centimes.

#endif // CAISSE_H