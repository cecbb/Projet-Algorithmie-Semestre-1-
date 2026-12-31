# Fiche module  : Boissons

**Responsable : Celia Bonucci**  
**Fichiers : boisson.h, boisson.c**

## Rôle du module

Le module Boissons permet de gérer le catalogue des boissons proposées par le distributeur automatique.

Il mémorise les informations de chaque boisson (nom, prix et stock), permet de consulter les boissons disponibles et de gérer les stocks après chaque vente.

## Structure de données

La structure `Boisson` contient les informations nécessaires pour chaque boisson :

- **nom** : nom de la boisson (Café, Thé, etc.).
- **prix** : prix de la boisson, exprimé en centimes.
- **stock** : quantité disponible dans le distributeur.

Les boissons sont regroupées dans un tableau appelé `catalogue`, contenant `NB_BOISSONS` éléments.

Chaque boisson est accessible grâce à son indice dans le tableau.

## Fonctions

Le module Boissons comporte 7 fonctions principales permettant de gérer le catalogue, la distribution et les stocks.

- **`boissons_init`** : initialise le catalogue en attribuant à chaque boisson son nom, son prix et un stock initial de 0.

- **`boissons_afficher_menu`** : affiche les boissons proposées avec leurs prix et indique celles qui sont en rupture de stock ou dont le stock est faible.

- **`boissons_disponible`** : vérifie si une boisson est disponible à partir de son indice. Renvoie 1 si elle est disponible et 0 sinon.

- **`boissons_prix`** : renvoie le prix d'une boisson en centimes à partir de son indice. Renvoie -1 si l'indice est invalide.

- **`boissons_servir`** : retire une unité du stock lorsqu'une boisson est distribuée. Affiche une alerte si le stock devient faible ou atteint 0. Renvoie 1 si la distribution est possible et 0 sinon.

- **`boissons_approvisionner`** : permet d'ajouter une quantité de boissons au stock. Vérifie que la quantité est positive et que la capacité maximale de 50 unités n'est pas dépassée. Renvoie 1 si le réapprovisionnement réussit et 0 sinon.

- **`boissons_afficher_stocks`** : affiche les quantités disponibles pour chaque boisson et signale les stocks faibles ou épuisés.

## Choix de conception

- **Utilisation d'une structure** : les informations d'une boisson sont regroupées dans une seule structure pour faciliter leur manipulation.
- **Utilisation d'un tableau** : le catalogue permet de gérer plusieurs boissons sans créer une variable différente pour chacune.
- **Prix en centimes** : les prix sont stockés sous forme d'entiers afin d'éviter les problèmes de précision liés aux nombres décimaux.
- **Séparation des fichiers** : `boisson.h` contient les déclarations nécessaires au module, tandis que `boisson.c` contient les fonctions.
- **Lien avec les autres modules** : le module Boissons fournit notamment les prix et les informations de disponibilité nécessaires au fonctionnement du distributeur. Le module Statistiques utilise les prix du catalogue pour calculer les recettes.

## Difficultés rencontrées

- **Comprendre les structures en C** : apprendre à accéder aux différents champs d'une structure avec la notation `catalogue[i].nom`, `catalogue[i].prix` ou `catalogue[i].stock`.
- **Initialiser un tableau de structures** : comprendre comment attribuer les informations à chaque boisson et utiliser `strcpy` pour enregistrer les noms.
- **Compiler le programme** : difficultés rencontrées avec GCC et la configuration du terminal dans Visual Studio Code.
- **Utiliser Git et GitHub** : comprendre le fonctionnement des branches, ajouter les fichiers du module et préparer leur intégration au projet commun.

## Améliorations apportées au module Boissons

Afin d'améliorer le fonctionnement du distributeur automatique, plusieurs modifications ont été réalisées dans les fichiers `boisson.c` et `boisson.h`.

### 1. Gestion des alertes de stock

Un système d'alerte a été ajouté pour mieux gérer la disponibilité des boissons.

- **Rupture de stock** : lorsqu'une boisson atteint un stock de 0, un message d'alerte est affiché.
- **Stock faible** : lorsqu'il reste 3 unités ou moins, un avertissement indique qu'un réapprovisionnement sera bientôt nécessaire.
- **Affichage du menu** : les boissons épuisées restent visibles dans le catalogue avec la mention « RUPTURE DE STOCK ».

Ces modifications permettent d'informer l'utilisateur sur la disponibilité des boissons.

### 2. Simplification de la gestion du catalogue

L'initialisation des boissons a été modifiée pour faciliter l'ajout de nouvelles références.

Les noms et les prix sont désormais regroupés dans deux tableaux, parcourus à l'aide d'une boucle `for`.

Cette organisation évite de répéter les mêmes instructions pour chaque boisson et simplifie les modifications du catalogue.

L'ajout d'une nouvelle boisson nécessite cependant toujours de modifier les tableaux et la constante `NB_BOISSONS`.

### 3. Amélioration du réapprovisionnement

La fonction `boissons_approvisionner` a été améliorée pour contrôler les quantités ajoutées au distributeur.

- **Capacité maximale** : le stock est limité à 50 unités par boisson.
- **Vérification des quantités** : les valeurs négatives ou nulles sont refusées.
- **Contrôle du dépassement** : le programme empêche d'ajouter une quantité supérieure à la capacité disponible.
- **Confirmation** : après un réapprovisionnement réussi, le nouveau stock est affiché.

Ces vérifications permettent de rendre la gestion des stocks plus fiable.

### 4. Impact sur les autres modules

Les noms et les paramètres des fonctions ont été conservés afin de maintenir leur compatibilité avec les autres modules du projet.

Cependant, certaines modifications concernent directement le module Affichage :

- Le menu présente désormais toutes les boissons, y compris celles qui sont indisponibles.
- Des messages d'alerte sont affichés automatiquement lorsque les stocks deviennent faibles ou sont épuisés.
- Des messages sont également affichés lors du réapprovisionnement.

Une coordination avec la responsable du module Affichage est donc nécessaire pour éviter les messages en double et garantir une interface cohérente.