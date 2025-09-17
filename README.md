# 7 Wonders Duel – Application Qt

Ce projet est une adaptation numérique du jeu de société **7 Wonders Duel** réalisée en C++ avec Qt. Il s'agit d'un projet étudiant visant à mettre en pratique la programmation orientée objet, la gestion d'interface graphique et la modélisation d'un jeu complexe.

## Fonctionnalités principales

- Jeu à 2 joueurs (humain ou IA)
- Interface graphique moderne avec Qt (sélection des cartes, merveilles, jetons, etc.)
- Gestion complète des règles officielles (victoire militaire, scientifique, points de victoire)
- Architecture modulaire (cartes, effets, joueurs, contrôleur...)
- Utilisation de ressources graphiques personnalisées

## Structure du projet

- `Code/` : code source principal (.cpp/.h)
- `Images/` : ressources graphiques (cartes, plateaux, jetons...)
- `Reports/` : documentation, rapports, ce README


**Prérequis :**
- Qt 5 ou 6 (Qt Creator recommandé)
- CMake ou qmake

## Explication de l'architecture

- **Affichage / Effet / Carte / Joueur / Plateau** : classes principales représentant les éléments du jeu
- **Controleur** : gère la logique du jeu et la communication entre l'interface et le modèle
- **QT_7Wapp** : point d'entrée de l'application Qt
- **Ressources** : images et fichiers UI pour l'affichage

