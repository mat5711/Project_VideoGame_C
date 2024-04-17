#include <SDL2/SDL.h>
#include <stdlib.h>
#include <SDL2/SDL_image.h>
#include <stdlib.h>
#include <stdio.h>
#include "fonction_annexe.h"

SDL_Rect name_dst = {450, 100, 600,200 };
SDL_Rect button_play_dst = {250, 400, 1000,200 };
SDL_Rect button_quit_dst = {250, 600, 1000,200 };

SDL_Rect button_niveau1_dst= {100, 350, 600,200 };
SDL_Rect button_niveau2_dst= {800, 350, 600,200 };
SDL_Rect button_niveau3_dst= {100, 650, 600,200 };
SDL_Rect button_niveau4_dst= {800, 650, 600,200 };
SDL_Rect go_back_boutton_dst = {1400, 850, 50,50 };



int main(int argc, char *argv[])
{
    int affiche = 0; //variable permettant de on se trouve a sur quel page 0 = menu|1 = choix du niveau|2=jeu|3=fiche technique 
    SDL_Window *window = NULL; //initalise la fenetre 
    SDL_Renderer *renderer = NULL; // initalise un render pour dessiner dans la fenetre 
    //SDL_Surface *img =NULL; //initialise une surface pour mettre une image
    int status = EXIT_FAILURE;
    SDL_Texture *texture = NULL; //initialise une texture pour mettre une image
    


    if (init_SDL() != 0) //intialise SDL
    {
        goto Quit ;
    }    

    if ( 0 != init_window_renderer( &window, &renderer)) //initalise le windows et le renderer 
    {
        goto Quit ;
    }

    SDL_Texture* tex_button_play = load_texture(renderer, "static/buttonplay.jpg");
    SDL_Texture* tex_button_quit = load_texture(renderer,"static/PP2I_image.webp");
    SDL_Texture* tex_image_jeu = load_texture(renderer, "static/PP2I_image.webp");
    SDL_Texture* tex_plage = load_texture(renderer, "static/bar1.jpg");
    SDL_Texture* tex_bar = load_texture(renderer, "static/plage.jpg");
    SDL_Texture* tex_button_niveau3 = load_texture(renderer, "static/PP2I_image.webp");
    SDL_Texture* tex_button_niveau4 = load_texture(renderer, "static/PP2I_image.webp");
    SDL_Texture* tex_go_back_boutton = load_texture(renderer, "static/PP2I_image.webp");


    SDL_Event event; 
    int running = 1 ;

    while (running) {  //boucle d'evenement
        if (SDL_PollEvent(&event)) {  //recupere les evenements
            switch (event.type){   //gere les case
                case SDL_QUIT :  //quitter le jeux 
                running = 0 ;
                break ;
                case SDL_KEYDOWN:   //appuyer sur n'importe 
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE:   //appuyer sur echap 
                        running = 0;
                        break;
                }
                break;
                case SDL_MOUSEMOTION :
                break;
                case SDL_MOUSEBUTTONDOWN: //deplacement de la souris 
                if ( affiche == 0 && 0 == boutton(event.motion.x,event.motion.y,button_quit_dst.x,button_quit_dst.y,button_quit_dst.x+button_quit_dst.w,button_quit_dst.y+button_quit_dst.h)){
                    running = 0;
                }
                if ( affiche == 0 && 0 == boutton(event.motion.x,event.motion.y,button_play_dst.x,button_play_dst.y,button_play_dst.x+button_play_dst.w,button_play_dst.y+button_play_dst.h)){
                affiche = 1;                
                }
                if ( affiche == 1 && 0 == boutton(event.motion.x,event.motion.y,go_back_boutton_dst.x,go_back_boutton_dst.y,go_back_boutton_dst.x+go_back_boutton_dst.w,go_back_boutton_dst.y+go_back_boutton_dst.h)){
                affiche = 0;                
                }
                if ( affiche == 1 && 0 == boutton(event.motion.x,event.motion.y,button_niveau1_dst.x,button_niveau1_dst.y,button_niveau1_dst.x+button_niveau1_dst.w,button_niveau1_dst.y+button_niveau1_dst.h)){
                affiche = 2;                
                }
                
                break;
            }
        }
        SDL_RenderClear(renderer);
        if (affiche == 0){
            SDL_RenderCopy(renderer, tex_image_jeu, NULL, &name_dst);
            SDL_RenderCopy(renderer, tex_button_quit, NULL, &button_quit_dst);
            SDL_RenderCopy(renderer, tex_button_play, NULL, &button_play_dst);
        }

        if(affiche == 1){
            SDL_RenderCopy(renderer, tex_image_jeu, NULL, &name_dst);
            SDL_RenderCopy(renderer, tex_bar, NULL, &button_niveau1_dst);
            SDL_RenderCopy(renderer, tex_plage, NULL, &button_niveau2_dst);
            SDL_RenderCopy(renderer, tex_button_niveau3, NULL, &button_niveau3_dst);
            SDL_RenderCopy(renderer, tex_button_niveau4, NULL, &button_niveau4_dst);
            SDL_RenderCopy(renderer, tex_go_back_boutton, NULL, &go_back_boutton_dst);
            }
        if (affiche == 2){
            SDL_RenderCopy(renderer, tex_bar, NULL, NULL);
        }
        if (affiche == 3){
            SDL_RenderCopy(renderer, tex_plage, NULL, NULL);
        }
        SDL_RenderPresent(renderer);
        
    
     
    }
    
Quit :
    if (window != NULL){
        SDL_DestroyWindow(window);
    }
    if (renderer != NULL){
        SDL_DestroyRenderer(renderer);
    }
    if (texture != NULL){
        SDL_DestroyTexture(texture);
    }
    SDL_Quit();
    return status;
}