/*
stats.h : MODULE 4 - STATISTIQUES
Responsable : <LOUNA GARRIDO>

Contrat du module : mémoriser les ventes dans un TABLEAU 2D
(jours x boissons) et afficher les bilans du jour et de la semaine.
Exemple : ventes[2][0] = 5  signifie  "le jour n°2, on a vendu
5 boissons de type 0 (cappuccino)".
 */

#ifndef STATS_H
#define STATS_H

#include "boisson.h"   /* on a besoin de NB_BOISSONS et de Boisson */

#define NB_JOURS 7      /* une semaine */

/*
 Pas de variable globale : on regroupe tout dans une structure
 que l'on passe aux fonctions (par adresse : Stats *s).
 */
typedef struct {
    int ventes[NB_JOURS][NB_BOISSONS];  /* le tableau 2D */
    int jour_courant;                   /* de 0 à NB_JOURS - 1 */
} Stats;

/* Met toutes les ventes à 0 et jour_courant à 0. */
void stats_init(Stats *s);

/* Enregistre UNE vente de la boisson d'indice 'indice_boisson'
 pour le jour courant. Renvoie 1 si c'est fait, 0 si indice invalide. */
int stats_enregistrer_vente(Stats *s, int indice_boisson);

/* Clôture la journée : passe au jour suivant.
 Renvoie 1 si on est passé au jour suivant, 0 si la semaine est terminée (jour_courant était déjà le dernier jour : il ne change alors pas). */
int stats_cloturer_jour(Stats *s);

/* Recette du jour courant, en centimes (ventes x prix). */
int stats_recette_jour(const Stats *s, const Boisson catalogue[NB_BOISSONS]);

/* Recette de toute la semaine, en centimes. */
int stats_recette_semaine(const Stats *s, const Boisson catalogue[NB_BOISSONS]);

/* Affiche le bilan du jour : nombre vendu par boisson + recette. */
void stats_afficher_bilan_jour(const Stats *s, const Boisson catalogue[NB_BOISSONS]);

/* Affiche le bilan de la semaine : le tableau jours x boissons + recette. */
void stats_afficher_bilan_semaine(const Stats *s, const Boisson catalogue[NB_BOISSONS]);

/* Renvoie l'indice de la boisson la plus vendue sur la semaine,
 ou -1 si aucune vente. En cas d'égalité, la première gagne. */
int stats_boisson_la_plus_vendue(const Stats *s);

#endif /* STATS_H */
