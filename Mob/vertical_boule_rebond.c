#include <SDL.h>
#include <stdbool.h>
#include <math.h>

typedef struct {
    int x, y;
    float vx, vy;
    int contacts; // Compteur pour le nombre de contacts avec le sol
    bool active;
} Projectile;

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Simulation de saut avec destruction de projectile",
                                          SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          800, 600,
                                          SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    bool running = true;
    SDL_Event event;

    // Propriétés du carré et de la simulation
    int mob_x = 375; // Position X du carré (centre horizontal)
    int mob_y = 500; // Position Y initiale du carré
    float velocity = 0; // Vitesse initiale
    const float gravity = 0.5f; // Accélération due à la gravité
    const int ground = 500; // Position du sol
    const float jump_velocity = -12.0f; // Vitesse initiale du saut
    bool onGround = true;
    Uint32 lastJumpTime = 0;
    const Uint32 jumpDelay = 1000; // Délai entre les sauts en millisecondes
    bool atPeak = false;

    // Initialisation du projectile
    Projectile projectile = {0, 0, -5.0, 0, 0, false}; // Vitesse horizontale -5, pas de mouvement vertical initial, aucun contact initial

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        // Mise à jour de la logique du jeu
        Uint32 currentTime = SDL_GetTicks();
        if (onGround && currentTime - lastJumpTime > jumpDelay) {
            velocity = jump_velocity;
            onGround = false;
            lastJumpTime = currentTime;
            atPeak = false;
        }

        if (!onGround) {
            mob_y += (int) velocity;
            velocity += gravity;
        }

        // Vérification si le mob est au pic de son saut
        if (!atPeak && velocity >= 0) { // Commence à redescendre
            atPeak = true;
            projectile.x = mob_x;
            projectile.y = mob_y;
            projectile.vy = 0; // Aucune vitesse verticale initiale
            projectile.active = true;
            projectile.contacts = 0; // Réinitialisation du compteur de contacts
        }

        // Mise à jour du projectile
        if (projectile.active) {
            projectile.x += (int) projectile.vx;
            projectile.y += (int) projectile.vy;
            projectile.vy += gravity; // Appliquer la gravité au projectile

            // Gestion des rebonds
            if (projectile.y >= ground) {
                projectile.y = ground;
                projectile.vy *= -0.6; // Inverser la vitesse verticale avec un facteur de restitution
                projectile.contacts++;

                // Désactiver le projectile après 3 contacts avec le sol
                if (projectile.contacts >= 3) {
                    projectile.active = false;
                }
            }

            // Désactivation du projectile s'il sort de la zone visible
            if (projectile.x < 0) {
                projectile.active = false;
            }
        }

        // Collision avec le sol
        if (mob_y >= ground) {
            mob_y = ground;
            velocity = 0;
            onGround = true;
        }

        // Rendu
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Fond noir
        SDL_RenderClear(renderer);

        SDL_Rect mobRect = {mob_x, mob_y, 50, 50}; // Carré de 50x50 pixels
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // Carré rouge
        SDL_RenderFillRect(renderer, &mobRect);

        if (projectile.active) {
            SDL_Rect projRect = {projectile.x, projectile.y, 10, 10}; // Projectile de 10x10 pixels
            SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // Projectile bleu
            SDL_RenderFillRect(renderer, &projRect);
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Environ 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
