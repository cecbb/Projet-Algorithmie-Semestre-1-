## Fiche module 3 : Interface

Responsable : Lara Sabine
Fichiers : interface.h, interface.c

## Rôle du module

Le module gère l'affichage et les saisies utilisateur, la configuration initiale (fond de caisse, stock, code propriétaire), les menus client et propriétaire, le déroulement complet d'une vente et la boucle principale du distributeur.

## Structure de données

Aucune structure propre au module : il manipule les structures partagées des autres modules (Caisse *c, Boisson catalogue[NB_BOISSONS], Stats *s) ainsi que le code propriétaire local (1000 à 9999).

## Fonctions
interface_vider_buffer : vide les caractères restants dans le clavier jusqu'à \n ou EOF.
interface_saisir_entier : lit une ligne avec fgets, vérifie la longueur et la validité numérique (strtol, errno, isspace), et renvoie un entier compris entre min et max.
interface_saisir_fond_caisse : demande le nombre initial de pièces (200, 100, 50, 20, 10, 5 centimes) et affiche la caisse.
interface_saisir_stock : demande le stock initial de chaque boisson du catalogue.
interface_saisir_code_proprietaire : demande le choix d'un code propriétaire entre 1000 et 9999.
interface_verifier_code : vérifie le code saisi face au code attendu. Renvoie 1 si correct, 0 sinon.
interface_afficher_menu_principal : affiche les boissons, leur prix, leur disponibilité, puis les options 8 (état de la caisse) et 9 (menu propriétaire).
interface_choisir_menu : fonction statique qui demande un choix entre 1 et 9 en refusant 6 et 7.
interface_menu_proprietaire : gère l'approvisionnement, la clôture du jour, l'arrêt de la machine et le bilan de la semaine. Renvoie 1 pour continuer, 0 pour arrêter.
interface_vente : vérifie la disponibilité, encaisse les pièces (avec annulation et remboursement), teste le rendu sur une copie de la caisse, sert la boisson, valide le paiement et enregistre la vente dans les statistiques.
interface_boucle_principale : initialise les modules, lance la configuration de démarrage puis exécute la boucle du distributeur.

## Choix de conception
Saisies sécurisées par fgets et strtol pour éviter les débordements et les boucles infinies sur les saisies invalides.
Test du rendu de monnaie sur une copie locale (Caisse caisse_test = *c;) afin de ne pas modifier la caisse réelle en cas d'annulation, de rupture tardive ou d'impossibilité de rendre la monnaie.
Montants conservés en centimes côté logique ; la division par 100.0 est faite uniquement à l'affichage.

## Difficultés rencontrées
Sécurisation des saisies clavier : gestion des lignes trop longues, des espaces en fin de ligne et des dépassements d'entiers.
Cohérence de la vente et du remboursement : annuler proprement et rembourser le client sans fausser l'état de la caisse ni enregistrer une vente ratée.
Coordination avec les autres modules : aligner les appels et les valeurs de retour de caisse, boisson et stats.

## Améliorations apportées

### 1. Affichage

Ajout bordures, meilleure présentation des boissons et alignement des prix
Organisation des différentes fonctionnalités en trois catégories: gestion, statistiques, navigation
Ajout encadrement pour mieux identifier les étapes de l'achat
Amélioration de la présentation du montant déjà payé et du montant restant à payer

### 2. Adaptation au module Boissons

Modification fonction interface_saisir_stock() pour limiter la saisie à 50 boissons maximum par type, au lieu de 1000
Modification menu principal pour afficher DISPONIBLE lorqu'il reste plus de 3 boissons, STOCK FAIBLE lorsqu'il reste entre 1 et 3 boissons, EPUISEE lorsque le stock est égal à 0
Suppression de la confirmation de réapprovisionnement

### 3. Intégration d'une nouvelle fonctionnalité statistique (évolution menu propriétaire)

Ajout d'une cinquième option dans le menu propriétaire: "Boisson la plus vendue"
Modification de la saisie pour accepter les choix de 0 à 5
Ajout d'un case 5 dans le switch du menu propriétaire
Utilisation de la fonction stats_boisson_la_plus_vendue(s) créée par Louna
Affichage du nom de la boisson la plus vendue
Affichage d'un message lorsqu'aucune vente n'a encore été enregistrée