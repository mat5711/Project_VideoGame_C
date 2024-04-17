#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>
#include "deplacement.h"

// Dimensions de la fenêtre
const int SCREEN_WIDTH = 640;
const int SCREEN_HEIGHT = 480;

// Dimensions du carré
const int SQUARE_SIZE = 50;

int main() {
    // Initialisation de SDL
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("Erreur lors de l'initialisation de SDL : %s\n", SDL_GetError());
        return 1;
    }

    // Création de la fenêtre
    SDL_Window* window = SDL_CreateWindow("Carré Rouge",
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SCREEN_WIDTH,
                                          SCREEN_HEIGHT,
                                          SDL_WINDOW_SHOWN); //Pour avoir un full screen, mettre à la place de cette ligne : SDL_WINDOW_FULLSCREEN
    if (window == NULL) {
        printf("Erreur lors de la création de la fenêtre : %s\n", SDL_GetError());
        return 1;
    }

    // Création du renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        printf("Erreur lors de la création du renderer : %s\n", SDL_GetError());
        return 1;
    }

    // Chargement de l'image, grâce à UNE TEXTURE (et pour avoir une texture, il faut une surface)
    SDL_Surface* tmp = IMG_Load("static/thomas.png");
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, tmp);
    SDL_FreeSurface(tmp); // on peut direct free la surface après avoir créé la texture, la surface ne sert qu'à créer la texture, une fois qu'on a la texture, on n'a plus besoin de la surface

    SDL_Surface* tmp2 = IMG_Load("static/thomasRetourne.png");
    SDL_Texture* texture2 = SDL_CreateTextureFromSurface(renderer, tmp2);
    SDL_FreeSurface(tmp2);

    SDL_Texture* texture_used;

    // Position du carré
    int squareX = SCREEN_WIDTH / 2 - SQUARE_SIZE / 2;
    int squareY = SCREEN_HEIGHT / 2 - SQUARE_SIZE / 2;

    // Variables pour la gestion des événements
    bool quit = false;
    SDL_Event e;



    int mouvement_avant = 0; // Image de 0 à 8 pour le sprite
    int x; // Position en x du sprite
    int y; // Position en y du sprite
    int mouvement_arriere = 0;

    // Boucle principale
    while (!quit) { //tant que NON quit est vrai, càd tant que quit est faux
        // Gestion des événements
        while (SDL_PollEvent(&e) != 0) { // Enfaite on rentre dans cette boucle, seulement quand on appuie sur les flèches, car ça créé un événement, et on rentre dans CETTE boucle uniquement quand il y a des événements en attentes, tout le reste du temps, on passe cette boucle et on exéute la suite de l'autre boucle
            if (e.type == SDL_QUIT) {
                quit = true;
            }
            else if (e.type == SDL_KEYDOWN) { // Détècte qu'on touche au clavier
                switch (e.key.keysym.sym) {
                    case SDLK_ESCAPE: // Touche Echap
                        quit = true;
                        break;
                    case SDLK_UP: // Flèche du haut
                        squareY -= 10;
                        break;
                    case SDLK_DOWN: // Flèche du bas
                        squareY += 10;
                        break;
                    case SDLK_LEFT: //  Flèche de gauche
                        squareX -= 10;
                        mouvement_arriere = mouvement_arriere + 1;
                        mouvement_avant = 0;
                        break;
                    case SDLK_RIGHT: // Flèche de droite
                        squareX += 10;
                        mouvement_avant = mouvement_avant + 1;
                        mouvement_arriere = 0;
                        break;
                }
            }
        }

        // Effacer l'écran
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);


        // Dessiner le carré
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); //couleur rouge
        SDL_Rect squareRect = {squareX, squareY, SQUARE_SIZE, SQUARE_SIZE}; //on crée un rectangle de taille SQUARE_SIZE, SQUARE_SIZE, et on le place aux coordonnées squareX, squareY
        SDL_RenderFillRect(renderer, &squareRect); //on remplit le rectangle avec la couleur rouge


        if (mouvement_avant == 0){
            x = deplacement_en_x_arriere(mouvement_arriere);
            y = deplacement_en_y_arriere(mouvement_arriere);
            texture_used = texture2;
        }
        else if (mouvement_arriere == 0){
            x = deplacement_en_x_avant(mouvement_avant);
            y = deplacement_en_y_avant(mouvement_avant);
            texture_used = texture;
        }


        //Ajoute l'image du perso (qu'on a MIS DANS NOTRE TEXTURE) au renderer
        SDL_Rect src = {x, y, 210/3, 210/3}; // par rapport à notre image, ici on dit qu'il part des coordonnées (0,0) et qu'il prend 210/3 en largeur et 210/3 en hauteur
        SDL_Rect dst = {100, 100, 300, 300}; // ici ça correspoond à ce qu'on veut afficher, on dit qu'il part des coordonnées (100,100) et qu'il prend 300 en largeur et 300 en hauteur
        SDL_RenderCopy(renderer,texture_used,&src,&dst); // on copie notre texture dans le renderer, en prenant en compte les coordonnées de src et dst

        //le perso est devant le carré rouge, car on a d'abord fait SDL_RenderFillRect, puis SDL_RenderCopy


        // Mettre à jour l'affichage
        SDL_RenderPresent(renderer);
        SDL_Delay(80); //on attend 16ms, pour avoir environ 60fps
    }





    // Libération des ressources
    SDL_DestroyRenderer(renderer);
    SDL_DestroyTexture(texture);
    SDL_DestroyWindow(window);
    SDL_Quit();


    return 0;
}
