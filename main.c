#include <SDL2/SDL.h>
#include <stdlib.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    SDL_Window *window = NULL; //initalise la fenetre 
    SDL_Renderer *renderer = NULL; // initalise un render pour dessiner dans la fenetre 
    int status = EXIT_FAILURE;
    if (SDL_Init(SDL_INIT_VIDEO) != 0) //intialise SDL
    {
        fprintf(stderr, "Erreur SDL_Init : %s", SDL_GetError()); //recupère les errreurs 
        goto Quit ;
    }    

    window = SDL_CreateWindow("Jeux PP2I", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              640, 480, SDL_WINDOW_SHOWN); //créé la fenetre 
    if(NULL == window)
    {
        fprintf(stderr, "Erreur SDL_CreateWindow : %s", SDL_GetError()); //recupère les errreurs de la fenetre
        goto Quit ;
    } 
    int run =1 ;
    renderer = SDL_CreateRenderer(window,-1,SDL_RENDERER_ACCELERATED); //créé le render
    if (renderer == NULL){
        fprintf(stderr, "Erreur SDL_create_render : %s", SDL_GetError()); //recupère les errreurs du render 
        goto Quit ;
    }
    status = EXIT_SUCCESS;
    while ( run == 1 ){
        SDL_Delay(1000);
    }


Quit :
    if (window != NULL){
        SDL_DestroyWindow(window);
    }
    if (renderer != NULL){
        SDL_DestroyRenderer(renderer);
    }
    SDL_Quit();
    return status;
}