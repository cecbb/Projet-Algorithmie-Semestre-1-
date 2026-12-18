#ifndef CAISSE_H
#define CAISSE_H

#define NB_PIECES 6

typedef struct {
    int pieces[NB_PIECES];
} Caisse;

void initCaisse(Caisse *caisse);
int encaisser(Caisse *caisse, int montant);
int rendreMonnaie(Caisse *caisse, int montant);

void rembourser(Caisse *caisse, int montant);
void afficherCaisse(const Caisse *caisse);

#endif // CAISSE_H