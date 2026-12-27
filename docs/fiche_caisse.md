# Fiche module 1 : Caisse

Responsable : Célia Thomas
Fichiers : caisse.h, caisse.c

## Rôle du module

Le module caisse gère les pièces de monnaie du distributeur
de boissons chaudes.

Il permet d'initialiser la caisse, d'encaisser les pièces
insérées par le client, de calculer le rendu de monnaie,
de rembourser un paiement et d'afficher l'état de la caisse.

Les pièces acceptées sont :
2 €, 1 €, 0,50 €, 0,20 €, 0,10 € et 0,05 €.

## Structure de données

Le module utilise une structure Caisse contenant notamment
deux tableaux :

- pieces[NB_PIECES] : quantités de pièces présentes dans la caisse.
- paiement[NB_PIECES] : quantités de pièces insérées pour le paiement en cours.

Les montants sont représentés en centimes avec des entiers
afin d'éviter les erreurs de calcul liées aux nombres réels.

## Fonctions

- chercherMonnaie : recherche récursivement une combinaison
  de pièces permettant de rendre exactement un montant.
- initCaisse : initialise les tableaux de la caisse à zéro.
- encaisser : vérifie si une pièce est acceptée et l'ajoute
  à la caisse ainsi qu'au paiement en cours.
- rendreMonnaie : vérifie si le rendu est possible et retire
  les pièces nécessaires de la caisse.
- afficherCaisse : affiche le nombre de pièces de chaque valeur
  et le montant total disponible.
- rembourser : retire de la caisse les pièces insérées pour
  le paiement en cours et réinitialise le tableau paiement.
- validerPaiement : remet à zéro le tableau paiement après
  validation de l'achat.

## Choix de conception

- Utilisation d'entiers en centimes pour éviter les erreurs
  d'arrondi.
- Utilisation de tableaux pour représenter les différentes
  valeurs de pièces.
- Passage de la structure Caisse par adresse afin de modifier
  directement son contenu.
- Utilisation d'une fonction récursive avec retour arrière
  (backtracking) pour rechercher une combinaison exacte de pièces.
- Prise en compte des quantités réellement disponibles dans
  la caisse.
- Recherche d'une solution avant de retirer les pièces,
  afin de ne pas modifier la caisse si le rendu est impossible.

## Difficultés rencontrées

- Comprendre la gestion des tableaux de pièces et du paiement
  en cours.
- Mettre en place la recherche des combinaisons possible pour le rendu de monnaie.
- Vérifier que le remboursement remet correctement à zéro
  le paiement.
- Tester la validation du paiement sans modifier les pièces
  conservées dans la caisse.

## Tests réalisés

Les tests ont été effectués localement avec test_caisse.c.

- Test de l'encaissement d'une pièce.
- Test du remboursement.
- Test de la validation du paiement.

Pour la validation, une pièce de 200 centimes a été insérée.

Avant validation, le tableau paiement contenait une pièce
de 200 centimes.

Après validation, toutes les cases du tableau paiement
étaient à zéro, tandis que la caisse conservait les
200 centimes encaissés.

## Évolution prévue

- Ajouter des tests automatisés pour les différents scénarios
  de rendu de monnaie.
- Vérifier le fonctionnement du module lors d'une vente
  complète avec les autres modules du distributeur.