#include <SDL2/SDL.h>
#include <stdlib.h>
#include <stdlib.h>
#include <SDL2/SDL_image.h>


const int w = 1500; //taille de la fennetre width
const int h = 960;  //taille de la fenntre hauteur

const char *name_game = "static/PP2I_image.webp";
extern SDL_Rect name_dst;

const char *button_play = "static/buttonplay.jpg";
extern SDL_Rect button_play_dst;

const char *button_quit = "static/PP2I_image.webp";
extern SDL_Rect button_quit_dst;

extern SDL_Rect button_niveau1_dst;
const char *button_niveau1 = "static/bar1.jpg";

extern SDL_Rect button_niveau2_dst;
const char *button_niveau2 = "static/plage.jpg";

extern SDL_Rect button_niveau3_dst;
const char *button_niveau3 = "static/PP2I_image.webp";

extern SDL_Rect button_niveau4_dst;
const char *button_niveau4 = "static/PP2I_image.webp";

extern SDL_Rect go_back_boutton_dst;
const char *go_back_boutton = "static/PP2I_image.webp";

int init_SDL(void){
    if (SDL_Init(SDL_INIT_VIDEO) != 0) //intialise SDL
    {
        fprintf(stderr, "Erreur S-DL_Init : %s", SDL_GetError()); //recupère les errreurs 
        return -1;
    }
    return 0;
}

int init_window_renderer(SDL_Window **window, SDL_Renderer **renderer) 
{
    if(0 != SDL_CreateWindowAndRenderer(w, h, SDL_WINDOW_SHOWN, window, renderer))
    {
        fprintf(stderr, "Erreur SDL_CreateWindowAndRenderer : %s", SDL_GetError());
        return -1;
    }
    return 0;
}

int load_image(SDL_Surface **img, SDL_Texture **texture, SDL_Renderer *renderer, const char *path){ //charge des images
    *img = IMG_Load(path);
    if (*img == NULL){
        fprintf(stderr, "Erreur SDL_LoadBMP: %s", SDL_GetError()); //recupère les errreurs du render 
        return -1;
    }
    
    *texture = SDL_CreateTextureFromSurface(renderer, *img);  
    if (*texture == NULL){
        fprintf(stderr, "Erreur SDL_CreateTextureFromSurface: %s", SDL_GetError()); //recupère les erreurs de la texture
        return -1;
    }
    SDL_FreeSurface(*img);
    return 0;
}

void print_image(SDL_Renderer *renderer, SDL_Texture *texture, SDL_Rect *dst){ //affiche les images
    SDL_RenderCopy(renderer, texture, NULL, dst); // nom du jeux
    //SDL_RenderPresent(renderer); // Update the screen
}

int boutton (int xpos,int ypos,int x1,int y1,int x2,int y2){ // fais un boutton 
    if (xpos > x1 && xpos < x2 && ypos > y1 && ypos < y2){
        return 0;
    }
    return -1;
}

int load_menu(SDL_Surface **img, SDL_Texture **texture, SDL_Renderer *renderer) 
{
    if ( 0 != load_image(img, texture, renderer, name_game)) 
    {
        return -1;
    }
    print_image(renderer, *texture, &name_dst);//nom du jeux

    if ( 0 != load_image(img, texture, renderer, button_play)) 
    {
        return -1;
    }
    print_image(renderer, *texture, &button_play_dst);// boutoon play

    if ( 0 != load_image(img, texture, renderer, button_quit))
    {
        return -1;
    }
    print_image(renderer, *texture, &button_quit_dst);// boutton quitter 
    return 0;
    SDL_FreeSurface(*img);

}

int load_choix_niveau(SDL_Surface **img, SDL_Texture **texture, SDL_Renderer *renderer){
    if ( 0 != load_image(img, texture, renderer, name_game))
    {
        return -1;
    }
    print_image(renderer, *texture, &name_dst);
    
    if ( 0 != load_image(img, texture, renderer, button_niveau1))
    {
        return -1;
    }
    print_image(renderer, *texture, &button_niveau1_dst);

    if ( 0 != load_image(img, texture, renderer, button_niveau2))
    {
        return -1;
    }
    print_image(renderer, *texture, &button_niveau2_dst);

    if ( 0 != load_image(img, texture, renderer, button_niveau3))
    {
        return -1;
    }
    print_image(renderer, *texture, &button_niveau3_dst);

    if ( 0 != load_image(img, texture, renderer, button_niveau4))
    {
        return -1;
    }
    print_image(renderer, *texture, &button_niveau4_dst);

    if ( 0 != load_image(img, texture, renderer, go_back_boutton))
    {
        return -1;
    }
    print_image(renderer, *texture, &go_back_boutton_dst);

    return 0;
    SDL_FreeSurface(*img);
}

