# CHANGELOG

## [v1.1] - 02/01/2027

### Ajouts

- Module boissons : alerte en cas de rupture de stock et d'avertissement quand le stock est faible (3 unités ou moins).
- Module boissons : catalogue initialisé à partir de deux tableaux (noms et prix) parcourus par une boucle, pour faciliter l'ajout de nouvelles boissons.
- Module boissons : réapprovisionnement plus fiable (quantités nulles ou négatives refusées, capacité maximale de 50 unités, affichage du nouveau stock).
- Module caisse : tests automatisés des différents scénarios de rendu de monnaie, et vérification du module lors d'une vente complète avec les autres modules.
- Module statistiques : fonction stats_boisson_la_plus_vendue, qui renvoie la boisson la plus vendue de la semaine.
- Menu propriétaire : nouveau choix 5, qui affiche la boisson la plus vendue.
- Module interface : amélioration de l'affichage.

### Tests réalisés

- Compilation complète avec make et les options -Wall et -Wextra.
- Vérification de scénarios sur le programme complet : paiement exact, rendu de monnaie, annulation, rendu impossible, pièce invalide, stock faible, rupture, réapprovisionnement, saisies invalides, code propriétaire, bilans du jour et de la semaine, boisson la plus vendue, clôture de sept journées et arrêt de la machine.

### Version

Évolutions du distributeur après la version cible v1.0.

## [v1.0] - 27/12/2026

### Ajouts

- Mise en place du programme principal du distributeur.
- Intégration des quatre modules : boissons, caisse,
  interface et statistiques.
- Initialisation du fond de caisse.
- Initialisation des stocks de boissons.
- Gestion des paiements avec les pièces acceptées.
- Gestion du rendu de monnaie et des remboursements.
- Validation des paiements.
- Gestion des stocks de boissons.
- Mise en place du menu utilisateur et du menu propriétaire.
- Ajout des fichiers de documentation des modules.
- Ajout du Makefile pour la compilation.

### Tests réalisés

- Compilation complète avec make sous Debian WSL.
- Compilation avec les options -Wall et -Wextra.
- Test d'une vente complète.
- Test du paiement et du rendu de monnaie.
- Test du paiement annulé/refusé.
- Test code propriétaire, menu propriétaire.

### Version

Première version fonctionnelle du distributeur
de boissons chaudes pour le jalon du 27 décembre.