# Projet PP2I – Jeu de plateforme en C avec SDL2

## Description
Ce projet est un jeu de plateforme réalisé dans le cadre du module PP2I.  
Le joueur incarne quatre personnages différents, chacun ayant ses forces et ses faiblesses.  
L’objectif est de franchir des niveaux remplis d’obstacles (trous, monstres, pics colorés, etc.), tout en collectant un maximum de pièces.  

## Dépendances

Le projet utilise la bibliothèque SDL2 et son extension SDL2_mixer.  
Sous Debian/Ubuntu, elles peuvent être installées avec les commandes suivantes :  
```bash
sudo apt update
sudo apt install libsdl2-dev libsdl2-mixer-dev
```

## Compilation et exécution

Pour compiler et lancer le jeu : 
- `make all`

Autres commandes disponibles :

- `make test` : compile uniquement sans exécuter le jeu  
- `make clean` : supprime les fichiers objets et l’exécutable  
- `make reload` : nettoie, recompile et lance le jeu  

## Comment jouer

1. **Lancer le jeu** :  
   Lorsque le jeu se lance, une fenêtre apparaît. Cliquez sur le bouton **Start**, représenté par une manette de jeu vidéo.  

2. **Choisir un monde** :  
   Sélectionnez le monde dans lequel vous souhaitez jouer en cliquant dessus.  

3. **Contrôles du personnage** :  
   - Déplacer le personnage : **flèches directionnelles**  
   - Sauter : **espace**  
   - Attaquer : **x**  

4. **Conseils stratégiques** :  
   Pendant le jeu, maintenez la touche **Tab** enfoncée pour afficher une pop-up expliquant les faiblesses de chaque personnage et comment changer de personnage.

## Structure du projet

| Fichier / Dossier        | Description                                                      |
|--------------------------|------------------------------------------------------------------|
| `main.c`                 | Point d’entrée du programme, gestion des boucles principales et des événements |
| `annexe.c`               | Initialisation de la fenêtre, du renderer, gestion des boutons et des collisions |
| `compteur_piece.c`       | Affichage du nombre de pièces collectées                         |
| `deplacement.c`          | Gestion des déplacements des personnages et des mobs            |
| `Makefile`               | Automatisation de la compilation et du lancement                |
| `static/`                | Ressources du jeu (images, sprites, musiques)                   |
| `Documentation.pdf`      | Documentation complète du projet                                 |

## Auteurs

- Ingrid Gompel
- Mathieu Breit
- Emmanuel Grenier
