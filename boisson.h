#ifndef BOISSONS_H
#define BOISSONS_H

/*
 MODULE 2 : BOISSONS
 Responsable : Celia BONUCCI

 Ce module permet de :
 - Gerer les boissons du distributeur
 - Connaitre leur prix
 - Gerer leur stock
 - Signaler les ruptures de stock
 - Faciliter l'ajout de nouvelles boissons
 - Controler le reapprovisionnement

 Les prix sont en centimes :
 80 = 0,80 euro
*/

/* Nombre de boissons du catalogue */
#define NB_BOISSONS 5

/* Taille maximale du nom d'une boisson */
#define TAILLE_NOM 30

/* Seuil d'alerte pour un stock faible */
#define SEUIL_ALERTE 3

/* Capacite maximale par boisson */
#define STOCK_MAX 50


/* Structure qui represente une boisson */
typedef struct {
    char nom[TAILLE_NOM];
    int prix;
    int stock;
} Boisson;


/* Initialise les boissons avec leur nom,
   leur prix et un stock de 0 */
void boissons_init(Boisson catalogue[]);


/* Affiche toutes les boissons et leur disponibilite */
void boissons_afficher_menu(Boisson catalogue[]);


/* Verifie si une boisson est disponible
   Renvoie 1 si oui, 0 sinon */
int boissons_disponible(Boisson catalogue[], int indice);


/* Renvoie le prix d'une boisson en centimes
   Renvoie -1 si l'indice est invalide */
int boissons_prix(Boisson catalogue[], int indice);


/* Enleve une boisson du stock
   Affiche une alerte si le stock devient faible ou nul
   Renvoie 1 si possible, 0 sinon */
int boissons_servir(Boisson catalogue[], int indice);


/* Ajoute des boissons au stock
   Verifie la quantite et la capacite maximale
   Renvoie 1 si possible, 0 sinon */
int boissons_approvisionner(Boisson catalogue[],
                           int indice, int quantite);


/* Affiche le stock de toutes les boissons
   et signale les stocks faibles ou epuises */
void boissons_afficher_stocks(Boisson catalogue[]);


#endif