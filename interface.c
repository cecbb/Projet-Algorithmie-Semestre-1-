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
/* Demande le stock initial de chaque boisson */
void interface_saisir_stock(Boisson catalogue[NB_BOISSONS])
{
    int i;

    printf("\n=== STOCK INITIAL ===\n");

    for (i = 0; i < NB_BOISSONS; i++)
    {
        printf("\nBoisson : %s\n", catalogue[i].nom);

        catalogue[i].stock = interface_saisir_entier(
            "Quantite initiale : ", 0, 1000);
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
    const Boisson catalogue[NB_BOISSONS])
{
    int i;

    printf("\n===== DISTRIBUTEUR DE BOISSONS =====\n");

    for (i = 0; i < NB_BOISSONS; i++)
    {
        printf("%d. %s - %.2f euros",
               i + 1,
               catalogue[i].nom,
               catalogue[i].prix / 100.0);

        if (catalogue[i].stock > 0)
        {
            printf(" (Disponible)\n");
        }
        else
        {
            printf(" (Rupture de stock)\n");
        }
    }

    printf("\n8. Etat de la caisse\n");
    printf("9. Menu proprietaire\n");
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
        printf("\n===== MENU PROPRIETAIRE =====\n");
       printf("1. Approvisionner les boissons\n");
       printf("2. Cloturer la journee\n");
       printf("3. Arreter la machine\n");
       printf("4. Consulter le bilan de la semaine\n");
       printf("0. Retour au menu principal\n");


        choix = interface_saisir_entier(
            "Votre choix : ", 0, 4);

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

                if (boissons_approvisionner(
                        catalogue, indice - 1, quantite))
                {
                    printf("Stock mis a jour !\n");
                }
                else
                {
                    printf("Erreur d'approvisionnement.\n");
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
    (void)c;
    (void)s;

    /* Verifier si la boisson est disponible */
    if (!boissons_disponible(catalogue, indice))
    {
        printf("\nCette boisson est indisponible.\n");
        return;
    }

    /* Afficher la boisson choisie */
    printf("\n===== ACHAT D'UNE BOISSON =====\n");

    printf("Boisson choisie : %s\n",
           catalogue[indice].nom);

    printf("Prix : %.2f euros\n",
           boissons_prix(catalogue, indice) / 100.0);

    printf("\nPaiement a programmer.\n");
}