# Distributeur de boissons chaudes

Projet de langage C, ISEN 1, Algorithmique et langage C, décembre 2026.

Un distributeur de boissons qui tourne en boucle et que seul le propriétaire peut arrêter : menu des boissons, paiement pièce par pièce, rendu de monnaie avec les pièces présentes en caisse, menu protégé par un code propriétaire, bilan des ventes du jour et de la semaine.

## Équipe

Les membres sont classées par numéro de module.

| Module | Membre | Compte GitHub | Rôle supplémentaire |
|---|---|---|---|
| 1. Caisse | Célia THOMAS | @ceceths | Responsable des envois |
| 2. Boissons | Celia BONUCCI | @cecbb | Chef de projet |
| 3. Interface | Lara SABINE | @LaraSab | aucun |
| 4. Statistiques | Louna GARRIDO | @LounaGarrido | aucun |

- **Chef de projet** : planning et réunions.
- **Responsable des envois** : seule membre qui dépose les fichiers dans le dossier de dépôt.

## Modules

Chaque module a un fichier d'en-tête `.h` (le contrat avec les autres) et un fichier source `.c`. Un responsable par module, nommée en tête de ses fichiers.

| Module | Fichiers | Contenu | Responsable |
|---|---|---|---|
| 1. Caisse | `caisse.h/.c` | Structure `Caisse`, encaissement, calcul du rendu, remboursement, état de la caisse | Célia THOMAS |
| 2. Boissons | `boissons.h/.c` | Structure `Boisson` (nom, prix, stock), catalogue en tableau de structures, menu, stocks | Celia BONUCCI |
| 3. Interface | `interface.h/.c`, `main.c` | Menus, saisies contrôlées, code propriétaire, déroulé d'une vente, boucle principale | Lara SABINE |
| 4. Statistiques | `stats.h/.c` | Tableau 2D des ventes (jours x boissons), bilan du jour et de la semaine, recettes | Louna GARRIDO |

Chacune de nous doit pouvoir expliquer l'ensemble du programme, pas seulement son module.

## Compiler et utiliser

*À compléter quand le `Makefile` et `main.c` seront sur `main`.*

Prérequis : `gcc` et `make`.

```
make            # compile le programme (cible all)
./distributeur  # lance le distributeur
make clean      # supprime les fichiers générés
```

Contraintes du projet : compilation avec `gcc -Wall -Wextra` sans avertissement, pas de variable globale.

## Versions

Chaque version est étiquetée (tag) sur GitHub, avec une Release et une note dans `CHANGELOG.md`.

| Version | Contenu | Statut |
|---|---|---|
| v0.x | Versions intermédiaires, qui compilent | <à compléter> |
| v1.0 | Version cible : tout le cahier des charges ci-dessus | <à compléter> |
| v1.1, v2.0… | Évolutions après v1.0 | <à compléter> |

## Organisation du travail

- Un dépôt public pour l'équipe, chacune commite avec son propre compte, régulièrement.
- Une branche par module (`module-caisse`, `module-boissons`, `module-interface`, `module-stats`), fusionnée dans `main` par une pull request relue par une autre membre.
- Les tâches sont des issues, assignées à une membre.
- Documents dans le dossier `docs/` : planning prévu puis réel, au moins 3 comptes rendus de réunion, une fiche par module écrite par sa responsable.

## Planning

| Date | Étape | Prévu | Réel |
|---|---|---|---|
| 16/12 | Équipe et responsable des envois déclarés | 16/12 à 23h59 | Fait |
| 17-18/12 | Jalon 1 : dépôt, README, 4 fichiers `.h`, issues, adresse du dépôt déposée | 18/12 à 23h59 | <à compléter> |
| 19-26/12 | Chaque module codé sur sa branche, pull requests, tag `v0.1`, réunion 1 | 26/12 | <à compléter> |
| 27/12 | Jalon 2 : version étiquetée qui compile et fait une vente complète | 27/12 à 23h59 | <à compléter> |
| 28-30/12 | Cahier des charges complet, tag `v1.0`, réunion 2 | 30/12 | <à compléter> |
| 31/12-02/01 | Évolutions après v1.0, rapport, diaporama, réunion 3 | 02/01 | <à compléter> |
| 03/01 | Rendu final : dernière version étiquetée, archive du code, rapport, diaporama | 03/01 à 23h59 | <à compléter> |
| 04/01 | Soutenance | Date à confirmer | <à compléter> |

## Utilisation de l'IA

Les IA que nous avons utilisées sont Claude et Copilot. Elles nous ont aidées a installer VS code et github ainsi qu'à comprendre les fichiers .h.

## Structure du dépôt

```
.
├── README.md
├── CHANGELOG.md
├── Makefile
├── main.c
├── caisse.h / caisse.c
├── boissons.h / boissons.c
├── interface.h / interface.c
├── stats.h / stats.c
└── docs/          (planning, comptes rendus de réunion, fiches modules)
```
