#ifndef BOISSONS_H // permet de vérifier que le programme n'est pas lancé ailleurs
#define BOISSONS_H // donc si boisson n'est pas défini alors on le défini

/* MODULE 2 : BOISSONS
   Responsable : Celia BONUCCI

   Ce module permet de :
   - Gerer les boissons du distributeur
   - Connaitre leur prix
   - Gerer leur stock

   Les prix sont en centimes :
   80 = 0,80 euro
*/

/* Nombre de boissons disponibles */
#define NB_BOISSONS 5

/* Taille maximale du nom d'une boisson */
#define TAILLE_NOM 30


/* Structure qui represente une boisson */
typedef struct {
    char nom[TAILLE_NOM];
    int prix;
    int stock;
} Boisson;


/* Initialise les 5 boissons avec leur nom,
   leur prix et un stock de 0 */
void boissons_init(Boisson catalogue[]);


/* Affiche les boissons qui ont du stock */
void boissons_afficher_menu(Boisson catalogue[]);


/* Verifie si une boisson est disponible
   Renvoie 1 si oui, 0 sinon */
int boissons_disponible(Boisson catalogue[], int indice);


/* Renvoie le prix d'une boisson en centimes */
int boissons_prix(Boisson catalogue[], int indice);


/* Enleve une boisson du stock
   Renvoie 1 si possible, 0 sinon */
int boissons_servir(Boisson catalogue[], int indice);


/* Ajoute des boissons au stock
   Renvoie 1 si possible, 0 sinon */
int boissons_approvisionner(Boisson catalogue[],
                           int indice, int quantite);


/* Affiche le stock de toutes les boissons */
void boissons_afficher_stocks(Boisson catalogue[]);


#endif