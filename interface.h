
/*
MODULE 3 - INTERFACE (avec main.c)
Responsable : Lara SABINE

Contrat du module :
- Affichage et saisies utilisateur
- Code proprietaire
- Deroulement d'une vente
- Boucle principale

Ce module utilise les trois autres modules.

MENU PRINCIPAL :
1 a 5 : choisir une boisson
8 : etat de la caisse
9 : menu proprietaire

MENU PROPRIETAIRE :
1 : approvisionner
2 : cloturer la journee
3 : arreter la machine
4 : consulter le bilan de la semaine
0 : retour au menu principal
*/
 
#ifndef INTERFACE_H
#define INTERFACE_H
 
#include "caisse.h"
#include "boissons.h"
#include "stats.h"
 
/* ---------- Saisies controlees ---------- */

/* Vide les caracteres restants apres une saisie. */
void interface_vider_buffer(void);

/* Demande un entier entre min et max. */
int interface_saisir_entier(const char *message, int min, int max);


/* ---------- Au demarrage ---------- */

/* Demande le nombre de pieces de chaque type. */
void interface_saisir_fond_caisse(Caisse *c);

/* Demande le stock initial de chaque boisson. */
void interface_saisir_stock(Boisson catalogue[NB_BOISSONS]);

/* Demande au proprietaire de choisir son code. */
int interface_saisir_code_proprietaire(void);


/* ---------- Pendant l'utilisation ---------- */

/* Verifie le code proprietaire.
   Renvoie 1 si correct, 0 sinon. */
int interface_verifier_code(int code_attendu);

/* Affiche le menu principal du distributeur. */
void interface_afficher_menu_principal(
    const Boisson catalogue[NB_BOISSONS]);

/* Gere une vente complete.
   Le paiement sera termine avec le module caisse. */
void interface_vente(Caisse *c,
                     Boisson catalogue[NB_BOISSONS],
                     Stats *s, int indice);

/* Affiche le menu proprietaire.
   Renvoie 1 pour continuer, 0 pour arreter. */
int interface_menu_proprietaire(
    Caisse *c,
    Boisson catalogue[NB_BOISSONS],
    Stats *s);

/* Gere la boucle principale du distributeur. */
void interface_boucle_principale(void);

#endif /* INTERFACE_H */
