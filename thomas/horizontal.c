#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

const int WINDOW_WIDTH = 640;
const int WINDOW_HEIGHT = 480;
const int SQUARE_SIZE = 50; // Taille du carré
const int MOVEMENT_BOUND_WIDTH = 400; // Largeur de la zone de déplacement

int main(int argc, char* argv[]) {
    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;
    // Calculer le début et la fin de la zone de déplacement
    int leftBound = (WINDOW_WIDTH - MOVEMENT_BOUND_WIDTH) / 2;
    int rightBound = leftBound + MOVEMENT_BOUND_WIDTH - SQUARE_SIZE;
    SDL_Rect square = {leftBound, WINDOW_HEIGHT / 2 - SQUARE_SIZE / 2, SQUARE_SIZE, SQUARE_SIZE};
    int speed = 10; // Vitesse de déplacement du carré
    bool running = true;
    bool directionRight = true; // Direction initiale vers la droite

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL n'a pas pu s'initialiser. SDL_Error: %s\n", SDL_GetError());
        return -1;
    }

    window = SDL_CreateWindow("Carré Mobile avec Zone de Déplacement Restreinte", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    while (running) {
        SDL_Event e;
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = false;
            }
        }

        // Mettre à jour la position du carré
        if (directionRight) {
            square.x += speed;
            if (square.x >= rightBound) {
                directionRight = false;
            }
        } else {
            square.x -= speed;
            if (square.x <= leftBound) {
                directionRight = true;
            }
        }

        // Effacer l'écran
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Dessiner le carré
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &square);

        // Mettre à jour l'écran
        SDL_RenderPresent(renderer);

        SDL_Delay(16); // Attendre un peu pour simuler 60 fps
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
