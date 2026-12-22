#include "stats.h"

void stats_init(Stats *s)
{
    int j, b;

    for (j = 0; j < NB_JOURS; j++) {
        for (b = 0; b < NB_BOISSONS; b++) {
            s->ventes[j][b] = 0;
        }
    }
    s->jour_courant = 0;
}

int stats_enregistrer_vente(Stats *s, int indice_boisson)
{
    if (indice_boisson < 0 || indice_boisson >= NB_BOISSONS) {
        return 0;
    }
    s->ventes[s->jour_courant][indice_boisson]++;
    return 1;
}