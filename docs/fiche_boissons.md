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

- **boissons_init** : initialise le catalogue en attribuant à chaque boisson son nom, son prix et son stock initial.
- **Affichage du catalogue** : permet de présenter les différentes boissons proposées avec leurs prix.
- **Vérification de la disponibilité** : permet de savoir si une boisson est encore en stock.
- **Gestion du stock** : permet de diminuer la quantité disponible lorsqu'une boisson est vendue.
- **Consultation des informations** : permet de récupérer les caractéristiques d'une boisson à partir de son indice.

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

## Évolution prévue

- Améliorer la gestion du réapprovisionnement des boissons.
- Ajouter une alerte lorsqu'une boisson est en rupture de stock.
- Faciliter l'ajout de nouvelles boissons au catalogue.
