# 🥷 Shadow Ninja

**Shadow Ninja** est un jeu de plateforme 2D développé en langage C avec la bibliothèque graphique **GfxLib**, dans le cadre d'un projet d'algorithmique réalisé en 2024.

Incarnez un chat ninja, explorez trois niveaux différents, affrontez des ennemis, récupérez des objets et tentez de survivre à des combats de plus en plus difficiles !

## 🎮 Présentation du jeu

- **Genre :** Plateforme 2D / Action
- **Langage :** C
- **Bibliothèque graphique :** GfxLib
- **Nombre de niveaux :** 3
- **Mode de jeu :** Solo
- **Système d'exploitation :** Linux

## ✨ Fonctionnalités

### Déplacements
- Déplacement fluide du personnage.
- Course.
- Saut et double saut.
- Possibilité d'écraser les ennemis en leur sautant dessus.

### Système de combat
- Attaques au corps-à-corps.
- Lancer de shurikens.
- Deux types d'ennemis avec des comportements différents.

### Niveaux
- Trois niveaux différents.
- Plusieurs types de plateformes.
- Caméra avec défilement fluide.
- Difficulté progressive.

### Ennemis et intelligence artificielle

**Samouraï bleu**
- Patrouille dans des zones prédéfinies.
- Poursuit activement le joueur.
- Effectue des attaques à distance avec son sabre.

**Ninja rouge**
- Apparaît dans les niveaux 2 et 3.
- Possède une vitesse et une agilité supérieures.
- Effectue des combos d'attaques au couteau.
- Résiste davantage aux coups.

### Interface et HUD
- Menu principal.
- Tutoriel interactif avec narration.
- Menu pause.
- Classement des scores sauvegardé dans un fichier.
- Barre de vie.
- Chronomètre et affichage du score.
- Compteurs de shurikens et d'étoiles.

### Fonctionnalités supplémentaires
- Prise en charge de la souris.
- Mode plein écran (F11).
- Effets sonores.
- Intelligence artificielle des ennemis.

## 🕹️ Commandes

| Touche | Action |
|---|---|
| Q / D | Se déplacer à gauche / à droite |
| Shift | Courir |
| Espace | Sauter / Double saut |
| X | Attaque au corps-à-corps |
| V | Lancer des shurikens |
| F11 | Activer / Désactiver le plein écran |
| Entrée | Sélectionner / Jouer |
| S | Consulter les scores |
| Échap | Pause / Quitter |

## 🐧 Installation et exécution sous Linux

**Shadow Ninja est compatible avec Linux** et peut être compilé directement à l'aide de la commande `make`.

### 1. Cloner le dépôt

```bash
git clone <repository-url>
cd Shadow-Ninja
```

### 2. Compiler le projet

Assurez-vous d'avoir installé les dépendances nécessaires, notamment le compilateur C et la bibliothèque GfxLib.

Lancez ensuite la commande :

```bash
make
```

Cette commande permet de compiler automatiquement le projet à partir du `Makefile`.

### 3. Lancer le jeu

Une fois la compilation terminée, exécutez le fichier généré :

```bash
./<nom-de-lexecutable>
```

Le nom de l'exécutable dépend de la configuration du `Makefile`.

## 🛠️ Technologies utilisées

- **C :** Développement de la logique du jeu, des algorithmes et des structures de données.
- **GfxLib :** Affichage graphique et gestion de la fenêtre du jeu.
- **Make :** Automatisation de la compilation.
- **Linux :** Environnement de développement et d'exécution.


## 📌 Informations sur le projet

**Shadow Ninja** est un projet algorithmique réalisé en 2024, utilisant le langage C et la bibliothèque graphique GfxLib.
