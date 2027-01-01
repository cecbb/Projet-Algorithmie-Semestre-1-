#include <stdio.h>
#include "interface.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>

/* Vide les caracteres restants dans le clavier */
void interface_vider_buffer(void)
{
    int caractere;

    while ((caractere = getchar()) != '\n' && caractere != EOF)
    {
    }
}

/* Demande un entier valide */
int interface_saisir_entier(const char *message, int min, int max)
{
    char ligne[100];
    char *fin;
    long nombre;

    while (1)
    {
        printf("%s", message);

        if (fgets(ligne, sizeof(ligne), stdin) == NULL)
        {
            printf("\nFin de la saisie.\n");
            exit(EXIT_FAILURE);
        }

        if (strchr(ligne, '\n') == NULL)
        {
            interface_vider_buffer();
            printf("Erreur : saisie trop longue.\n");
            continue;
        }

        errno = 0;
        nombre = strtol(ligne, &fin, 10);

        while (isspace((unsigned char)*fin))
        {
            fin++;
        }

        if (fin == ligne || *fin != '\0' || errno == ERANGE
            || nombre < min || nombre > max)
        {
            printf("Erreur : entrez un entier entre %d et %d.\n",
                   min, max);
        }
        else
        {
            return (int)nombre;
        }
    }
}
/* Demande au proprietaire le fond de caisse initial */
void interface_saisir_fond_caisse(Caisse *caisse)
{
    int valeurs[NB_PIECES] = {200, 100, 50, 20, 10, 5};
    int i;
    int quantite;

    printf("\n=== FOND DE CAISSE INITIAL ===\n");

    for (i = 0; i < NB_PIECES; i++)
    {
        printf("\nPieces de %d centimes\n", valeurs[i]);

        quantite = interface_saisir_entier(
            "Quantite initiale : ", 0, 1000);

        caisse->pieces[i] = quantite;
    }

    printf("\nFond de caisse enregistre !\n");
    afficherCaisse(caisse);
}
/* Demande le stock initial de chaque boisson */
void interface_saisir_stock(Boisson catalogue[NB_BOISSONS])
{
    int i;

    printf("\n=== STOCK INITIAL ===\n");

    for (i = 0; i < NB_BOISSONS; i++)
    {
        printf("\nBoisson : %s\n", catalogue[i].nom);

        catalogue[i].stock = interface_saisir_entier(
            "Quantite initiale (0 a 50) : ", 0, 50);
    }
}


/* Demande au proprietaire de choisir son code */
int interface_saisir_code_proprietaire(void)
{
    int code;

    printf("\n=== CODE PROPRIETAIRE ===\n");

    code = interface_saisir_entier(
        "Choisissez un code entre 1000 et 9999 : ",
        1000, 9999);

    return code;
}


/* Verifie le code proprietaire */
int interface_verifier_code(int code_attendu)
{
    int code;

    code = interface_saisir_entier(
        "Entrez le code proprietaire : ",
        1000, 9999);

    if (code == code_attendu)
    {
        printf("Code correct !\n");
        return 1;
    }

    printf("Code incorrect !\n");
    return 0;
}
/* Affiche le menu principal du distributeur */
void interface_afficher_menu_principal(
    Boisson catalogue[NB_BOISSONS])
{
    int i;

    printf("\n");
    printf("===============================================\n");
    printf("          DISTRIBUTEUR DE BOISSONS             \n");
    printf("===============================================\n");

    printf("\n");
    printf("--------------- NOS BOISSONS ------------------\n");

    for (i = 0; i < NB_BOISSONS; i++)
    {
        printf("%d. %-18s %6.2f euros",
               i + 1,
               catalogue[i].nom,
               catalogue[i].prix / 100.0);

       if (catalogue[i].stock == 0)
{
    printf("  [EPUISEE]\n");
}
else if (catalogue[i].stock <= 3)
{
    printf("  [STOCK FAIBLE : %d restants]\n",
           catalogue[i].stock);
}
else
{
    printf("  [Disponible]\n");
}
    }

    printf("-----------------------------------------------\n");

    printf("\n");
    printf("--------------- AUTRES OPTIONS ----------------\n");
    printf("8. Etat de la caisse\n");
    printf("9. Menu proprietaire\n");

    printf("===============================================\n");
}

/* Demande le choix du client */
static int interface_choisir_menu(void)
{
    int choix;

    do
    {
        choix = interface_saisir_entier(
            "Votre choix : ", 1, 9);

        if (choix >= 6 && choix <= 7)
        {
            printf("Choix invalide !\n");
        }

    } while (choix == 6 || choix == 7);

    return choix;
}
/* Menu reserve au proprietaire */
int interface_menu_proprietaire(Caisse *c,
                               Boisson catalogue[NB_BOISSONS],
                               Stats *s)
{
    int choix;
    int indice;
    int quantite;

(void)c;

    do
    {
       printf("\n");
printf("===============================================\n");
printf("               MENU PROPRIETAIRE               \n");
printf("===============================================\n");

printf("\n--------------- GESTION -----------------------\n");
printf("1. Approvisionner les boissons\n");
printf("2. Cloturer la journee\n");
printf("3. Arreter la machine\n");

printf("\n------------- STATISTIQUES --------------------\n");
printf("4. Consulter le bilan de la semaine\n");
printf("5. Boisson la plus vendue\n");

printf("\n--------------- NAVIGATION --------------------\n");
printf("0. Retour au menu principal\n");

printf("===============================================\n");

        choix = interface_saisir_entier(
            "Votre choix : ", 0, 5);

        switch (choix)
        {
            case 1:
                printf("\n===== APPROVISIONNEMENT =====\n");

                boissons_afficher_stocks(catalogue);

                indice = interface_saisir_entier(
                    "Numero de la boisson (1 a 5) : ",
                    1, NB_BOISSONS);

                quantite = interface_saisir_entier(
                    "Quantite a ajouter : ", 1, 1000);

                if (!boissons_approvisionner(
        catalogue, indice - 1, quantite))
{
    printf("Approvisionnement non effectue.\n");
}
                break;

            case 2:
                printf("\n===== BILAN DU JOUR =====\n");

                stats_afficher_bilan_jour(s, catalogue);

                if (stats_cloturer_jour(s))
                {
                    printf("Journee cloturee !\n");
                }
                else
                {
                    printf("Fin de la semaine atteinte.\n");
                }
                break;

            case 3:
                printf("\nArret de la machine...\n");
                return 0;
            case 4:
                printf("\n===== BILAN DE LA SEMAINE =====\n");

                stats_afficher_bilan_semaine(s, catalogue);

                break;
                case 5:
    indice = stats_boisson_la_plus_vendue(s);
    if (indice >= 0)
    {
        printf("\nBoisson la plus vendue : %s\n",
               catalogue[indice].nom);
    }
    else
    {
        printf("\nAucune vente enregistree.\n");
    }
    break;
            case 0:
                printf("\nRetour au menu principal.\n");
                break;
        }

    } while (choix != 0);

    return 1;
}

/* Boucle principale du distributeur */
void interface_boucle_principale(void)
{
    Caisse caisse;
    Boisson catalogue[NB_BOISSONS];
    Stats stats;
    int code_proprietaire;
    int choix;
    int machine_active = 1;

    /* Initialisation des modules */
    initCaisse(&caisse);
    boissons_init(catalogue);
    stats_init(&stats);

    /* Configuration au demarrage */
    interface_saisir_fond_caisse(&caisse);
    interface_saisir_stock(catalogue);
    code_proprietaire = interface_saisir_code_proprietaire();

    /* Fonctionnement continu */
    while (machine_active)
    {
        interface_afficher_menu_principal(catalogue);

        choix = interface_choisir_menu();

        if (choix >= 1 && choix <= NB_BOISSONS)
        {
            interface_vente(
                &caisse, catalogue, &stats, choix - 1);
        }
        else if (choix == 8)
        {
            if (interface_verifier_code(code_proprietaire))
            {
                afficherCaisse(&caisse);
            }
        }
        else if (choix == 9)
        {
            if (interface_verifier_code(code_proprietaire))
            {
                machine_active = interface_menu_proprietaire(
                    &caisse, catalogue, &stats);
            }
        }
    }

    printf("\nArret du distributeur.\n");
}

/* Gere une vente de boisson */
void interface_vente(Caisse *c,
                     Boisson catalogue[NB_BOISSONS],
                     Stats *s, int indice) 
{

       
    /* Valeurs des pieces acceptees en centimes */
int valeurs[NB_PIECES] = {200, 100, 50, 20, 10, 5};
/* Variables pour gerer le paiement */
int montant_paye = 0;
int prix;
int monnaie;
int piece;
int i;

    /* Verifier si la boisson est disponible */
    if (!boissons_disponible(catalogue, indice))
    {
        printf("\nCette boisson est indisponible.\n");
        return;
    }

    /* Afficher la boisson choisie */
   printf("\n");
printf("===============================================\n");
printf("                ACHAT D'UNE BOISSON            \n");
printf("===============================================\n");

    printf("Boisson choisie : %s\n",
           catalogue[indice].nom);

    printf("Prix : %.2f euros\n",
           boissons_prix(catalogue, indice) / 100.0);
           /* Recuperer le prix de la boisson en centimes */
prix = boissons_prix(catalogue, indice);

   /* Saisie des pieces pendant la vente */
while (montant_paye < prix)
{
    printf("\n-----------------------------------------------\n");
printf("                  PAIEMENT                     \n");
printf("-----------------------------------------------\n");

printf("Montant deja paye : %6.2f euros\n",
       montant_paye / 100.0);

printf("Reste a payer     : %6.2f euros\n",
       (prix - montant_paye) / 100.0);

printf("-----------------------------------------------\n");

    printf("\nPieces acceptees : 200, 100, 50, 20, 10, 5 centimes\n");
    printf("Entrez 0 pour annuler la vente.\n");

    piece = interface_saisir_entier(
        "Valeur de la piece en centimes : ", 0, 200);

    /* Annulation de la vente */
if (piece == 0)
{
    printf("\nVente annulee.\n");

    /* Rembourser les pieces inserees par le client */
rembourser(c, montant_paye);
    printf("Montant rembourse : %.2f euros\n",
           montant_paye / 100.0);

    return;
}

    /* Verifier si la piece est acceptee */
    for (i = 0; i < NB_PIECES; i++)
    {
        if (piece == valeurs[i])
        {
            break;
        }
    }

    if (i == NB_PIECES)
    {
        printf("Piece non acceptee.\n");
        continue;
    }

    /* Enregistrer la piece dans la caisse */
    if (encaisser(c, piece))
    {

        montant_paye += piece;

        printf("Piece acceptee !\n");
    }
}
/* Calculer la monnaie a rendre */
 monnaie = montant_paye - prix;

/* Verifier une derniere fois la disponibilite */
if (!boissons_disponible(catalogue, indice))
{
    printf("\nBoisson devenue indisponible.\n");
    rembourser(c, montant_paye);
    return;
}
/* Tester le rendu sans modifier la vraie caisse */
Caisse caisse_test = *c;

/* Verifier si la caisse peut rendre la monnaie */
if (!rendreMonnaie(&caisse_test, monnaie))
{
    printf("\nImpossible de rendre la monnaie.\n");
    printf("Vente annulee.\n");

   /* Rembourser les pieces inserees par le client */
rembourser(c, montant_paye);


    printf("Montant rembourse : %.2f euros\n",
           montant_paye / 100.0);

    return;
}


/* Distribuer la boisson */
if (boissons_servir(catalogue, indice))
{
    /* Appliquer le rendu de monnaie a la caisse */
*c = caisse_test;
    printf("\nPaiement accepte !\n");
     printf("Monnaie rendue : %.2f euros\n",
           monnaie / 100.0);
    printf("\nBoisson distribuee avec succes !\n");
    /* Valider definitivement le paiement */
    validerPaiement(c);
    /* Enregistrer la vente dans les statistiques */
    if (stats_enregistrer_vente(s, indice))
    {
        printf("Vente enregistree dans les statistiques.\n");
    }
    else
    {
        printf("Erreur : vente non enregistree dans les statistiques.\n");
    }
}
else
{
    printf("\nErreur : impossible de distribuer la boisson.\n");

    /* Rembourser les pieces inserees */
    rembourser(c, montant_paye);

    printf("Vente annulee.\n");
    printf("Montant rembourse : %.2f euros\n",
           montant_paye / 100.0);

    return;
}

}