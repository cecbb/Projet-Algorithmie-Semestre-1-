
 interface.h : MODULE 3 - INTERFACE (avec main.c)
Responsable : <Lara SABINE>

 Contrat du module : tout ce qui parle à l'utilisateur (affichage, saisies),
 le code propriétaire, le déroulé d'une vente et la boucle principale.

 Ce module utilise les trois autres : il en inclut donc les .h.

 MENU PRINCIPAL (proposition) :
   1 à 5 : choisir une boisson (numéro = indice + 1)
   8     : état de la caisse        (protégé par le code propriétaire)
   9     : menu propriétaire        (protégé par le code propriétaire)

 MENU PROPRIÉTAIRE :
   1 approvisionner | 2 clôturer la journée | 3 arrêter la machine
   0 retour au menu principal

 
#ifndef INTERFACE_H
#define INTERFACE_H
 
#include "caisse.h"
#include "boissons.h"
#include "stats.h"
 
 ---------- Saisies contrôlées (ne jamais planter !) ---------- 
  Vide ce qui reste dans le clavier après une saisie (évite les boucles
 infinies quand l'utilisateur tape des lettres au lieu d'un nombre). 
void interface_vider_buffer(void);
 
 Affiche 'message', puis redemande tant que la saisie n'est pas un entier
 compris entre min et max (inclus). Renvoie l'entier valide.
 Fonction clé : toutes les autres saisies s'appuient dessus. 
int interface_saisir_entier(const char *message, int min, int max);
 
 ---------- Au démarrage ---------- 
 
 Demande le fond de caisse : combien de pièces de chaque type. 
void interface_saisir_fond_caisse(Caisse *c);
 
 Demande le stock initial de chaque boisson. 
void interface_saisir_stock(Boisson catalogue[NB_BOISSONS]);
 
 Demande au propriétaire de choisir son code (entier) et le renvoie. 
int interface_saisir_code_proprietaire(void);
 
 ---------- Pendant l'utilisation ---------- 
 
 Demande le code et le compare à 'code_attendu'.
 Renvoie 1 si le code est bon, 0 sinon. 
int interface_verifier_code(int code_attendu);
 
 Affiche le menu principal (boissons disponibles + choix 8 et 9). 
void interface_afficher_menu_principal(const Boisson catalogue[NB_BOISSONS]);
 
 Déroule UNE vente complète pour la boisson d'indice 'indice' :
   1. le client insère les pièces une par une jusqu'à atteindre le prix
      (ou annule : remboursement)
   2. on calcule le rendu avec caisse_calculer_rendu()
   3. rendu possible   -> on rend la monnaie, on sert la boisson
                          (boissons_servir) et on compte la vente
                          (stats_enregistrer_vente)
      rendu impossible -> on rembourse le client, rien n'est servi

void interface_vente(Caisse *c, Boisson catalogue[NB_BOISSONS],
                     Stats *s, int indice);
 
 Menu propriétaire (choix 9). À appeler seulement si le code est bon.
 Renvoie 1 si la machine doit continuer, 0 si le propriétaire l'arrête. 
int interface_menu_proprietaire(Caisse *c, Boisson catalogue[NB_BOISSONS],
                                Stats *s);
 

 Boucle principale : appelée par main().
 Fait l'initialisation (caisse, boissons, stats, code), puis tourne en
 boucle jusqu'à ce que le propriétaire arrête la machine.
 Les variables (Caisse, catalogue, Stats, code) sont déclarées ICI,
 dans une fonction : pas de variable globale.

void interface_boucle_principale(void);
 
#endif /* INTERFACE_H */