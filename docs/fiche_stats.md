# Fiche module 4 : Statistiques

Responsable : Louna Garrido 
Fichiers : stats.h, stats.c

## Rôle du module

Le module mémorise les ventes du distributeur dans un tableau à deux
dimensions (jours x boissons), calcule les recettes et affiche les bilans
du jour et de la semaine.

## Structure de données

```c
typedef struct {
    int ventes[NB_JOURS][NB_BOISSONS];
    int jour_courant;
} Stats;
```

- ventes[j][b] : nombre de boissons d'indice b vendues le jour j.
- jour_courant : jour en cours, de 0 à NB_JOURS - 1 (une semaine, soit 7 jours).

## Fonctions

- stats_init : met toutes les ventes à 0 et le jour courant à 0.
- stats_enregistrer_vente : ajoute une vente pour le jour courant. Renvoie 1 si c'est fait, 0 si l'indice de la boisson est invalide.
- stats_cloturer_jour : passe au jour suivant. Renvoie 1 si on est passé au jour suivant, 0 si la semaine est terminée.
- stats_recette_jour : recette du jour courant, en centimes (ventes x prix).
- stats_recette_semaine : recette de toute la semaine, en centimes.
- stats_afficher_bilan_jour : affiche le nombre vendu par boisson et la recette du jour.
- stats_afficher_bilan_semaine : affiche le tableau jours x boissons et la recette de la semaine.

## Choix de conception

- Pas de variable globale : tout est dans la structure Stats, passée par adresse (Stats *s) aux fonctions. Les fonctions qui ne modifient rien prennent const Stats *s.
- Montants en centimes, dans des entiers, pour éviter les erreurs des nombres réels. À l'affichage, recette / 100 donne les euros et recette % 100 les centimes.
- Lien avec le module Boissons : les recettes utilisent le prix de chaque boisson dans le catalogue (catalogue[b].prix).

## Difficultés rencontrées

- Comprendre le passage par adresse et l'écriture s->ventes[j][b].
- Affichage des accents : dans le terminal PowerShell, Café et Thé s'affichaient avec des caractères incorrects. C'était un problème d'encodage du terminal que j'ai réglé avec la commande chcp 65001.
- Utiliser Git et GitHub : branches, pull requests, résolution des blocages de Windows.

## Évolution prévue

- Boisson la plus vendue de la semaine, ajoutée après la v1.0.