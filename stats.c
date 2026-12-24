#include "stats.h"
#include <stdio.h>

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
int stats_cloturer_jour(Stats *s)
{
    if (s->jour_courant >= NB_JOURS - 1) {
        return 0;   /* semaine terminée, on ne change pas */
    }
    s->jour_courant++;
    return 1;
}

int stats_recette_jour(const Stats *s, const Boisson catalogue[NB_BOISSONS])
{
    int b;
    int total = 0;

    for (b = 0; b < NB_BOISSONS; b++) {
        total += s->ventes[s->jour_courant][b] * catalogue[b].prix;
    }
    return total;
}

int stats_recette_semaine(const Stats *s, const Boisson catalogue[NB_BOISSONS])
{
    int j, b;
    int total = 0;

    for (j = 0; j < NB_JOURS; j++) {
        for (b = 0; b < NB_BOISSONS; b++) {
            total += s->ventes[j][b] * catalogue[b].prix;
        }
    }
    return total;
}
void stats_afficher_bilan_jour(const Stats *s, const Boisson catalogue[NB_BOISSONS])
{
    int b;
    int recette = stats_recette_jour(s, catalogue);

    printf("=== Bilan du jour %d ===\n", s->jour_courant + 1);
    for (b = 0; b < NB_BOISSONS; b++) {
        printf("%-15s : %d vendu(s)\n", catalogue[b].nom,
               s->ventes[s->jour_courant][b]);
    }
    printf("Recette du jour : %d,%02d euros\n", recette / 100, recette % 100);
}

void stats_afficher_bilan_semaine(const Stats *s, const Boisson catalogue[NB_BOISSONS])
{
    int j, b;
    int recette = stats_recette_semaine(s, catalogue);

    printf("=== Bilan de la semaine ===\n");
    printf("%-15s", "Boisson");
    for (j = 0; j < NB_JOURS; j++) {
        printf(" J%d", j + 1);
    }
    printf("\n");

    for (b = 0; b < NB_BOISSONS; b++) {
        printf("%-15s", catalogue[b].nom);
        for (j = 0; j < NB_JOURS; j++) {
            printf(" %2d", s->ventes[j][b]);
        }
        printf("\n");
    }
    printf("Recette de la semaine : %d,%02d euros\n", recette / 100, recette % 100);
}
int stats_boisson_la_plus_vendue(const Stats *s)
{
    int j, b;
    int total;
    int max = 0;
    int meilleure = -1;

    for (b = 0; b < NB_BOISSONS; b++) {
        total = 0;
        for (j = 0; j < NB_JOURS; j++) {
            total += s->ventes[j][b];
        }
        if (total > max) {
            max = total;
            meilleure = b;
        }
    }
    return meilleure;
}