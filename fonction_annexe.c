#include <SDL2/SDL.h>
#include <stdlib.h>
#include <stdlib.h>
#include <SDL2/SDL_image.h>
#include "fonction_annexe.h"


const int screen_width = 1500; //taille de la fennetre width
const int scren_height = 960;  //taille de la fenntre hauteur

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
    if(0 != SDL_CreateWindowAndRenderer(screen_width, scren_height, SDL_WINDOW_SHOWN, window, renderer))
    {
        fprintf(stderr, "Erreur SDL_CreateWindowAndRenderer : %s", SDL_GetError());
        return -1;
    }
    return 0;
}


int boutton (int xpos,int ypos,int x1,int y1,int x2,int y2){ // fais un boutton 
    if (xpos > x1 && xpos < x2 && ypos > y1 && ypos < y2){
        return 0;
    }
    return -1;
}

SDL_Texture* load_texture(SDL_Renderer *renderer, const char *path){
    SDL_Surface *img = IMG_Load(path);
    if (NULL == img)
    {
        fprintf(stderr, "Erreur IMG_Load : %s", SDL_GetError());
        return NULL;
    }
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, img);
    SDL_FreeSurface(img);
    if (NULL == texture)
    {
        fprintf(stderr, "Erreur SDL_CreateTextureFromSurface : %s", SDL_GetError());
        return NULL;
    }
    return texture;
}


void Quit_SDL(SDL_Window *window, SDL_Renderer *renderer, SDL_Texture *texture){
    if (NULL != texture){
        SDL_DestroyTexture(texture);
    }
    if (NULL != renderer){
        SDL_DestroyRenderer(renderer);
    }
    if (NULL != window){
        SDL_DestroyWindow(window);
    }
    SDL_Quit();
}


int deplacement_en_x_avant(int mvt){
    if (mvt%9 == 1){
        return 0;
    }
    else if (mvt%9 == 2){
        return 100;
    }
    else if (mvt%9 == 3){
        return 200;
    }
    else if (mvt%9 == 4){
        return 300;
    }
    else if (mvt%9 == 5){
        return 400;
    }
    else if (mvt%9 == 6){
        return 0;
    }
    else if (mvt%9 == 7){
        return 100;
    }
    else if (mvt%9 == 8){
        return 200;
    }
    else if (mvt%9 == 0){
        return 300;
    }    
    else{
        return 0;
    }
}


int deplacement_en_y_avant(int mvt){
    if (mvt%9 == 1){
        return 0;
    }
    else if (mvt%9 == 2){
        return 0;
    }
    else if (mvt%9 == 3){
        return 0;
    }
    else if (mvt%9 == 4){
        return 0;
    }
    else if (mvt%9 == 5){
        return 0;
    }
    else if (mvt%9 == 6){
        return 100;
    }
    else if (mvt%9 == 7){
        return 100;
    }
    else if (mvt%9 == 8){
        return 100;
    }
    else if (mvt%9 == 0){
        return 100;
    }
    else{
        return 0;
    }
}


int deplacement_en_x_arriere(int mvt){
    if (mvt%9 == 1){
        return 400;
    }
    else if (mvt%9 == 2){
        return 0;
    }
    else if (mvt%9 == 3){
        return 100;
    }
    else if (mvt%9 == 4){
        return 200;
    }
    else if (mvt%9 == 5){
        return 300;
    }
    else if (mvt%9 == 6){
        return 400;
    }
    else if (mvt%9 == 7){
        return 0;
    }
    else if (mvt%9 == 8){
        return 100;
    }
    else if (mvt%9 == 0){
        return 200;
    }
    else{
        return 0;
    }
}

int deplacement_en_y_arriere(int mvt){
    if (mvt%9 == 1){
        return 100;
    }
    else if (mvt%9 == 2){
        return 200;
    }
    else if (mvt%9 == 3){
        return 200;
    }
    else if (mvt%9 == 4){
        return 200;
    }
    else if (mvt%9 == 5){
        return 200;
    }
    else if (mvt%9 == 6){
        return 200;
    }
    else if (mvt%9 == 7){
        return 300;
    }
    else if (mvt%9 == 8){
        return 300;
    }
    else if (mvt%9 == 0){
        return 300;
    }
    else{
        return 0;
    }
}

bool collision(SDL_Rect* rect1, SDL_Rect* rect2){
    if (rect1->x + rect1->w < rect2->x || rect1->x > rect2->x + rect2->w || rect1->y + rect1->h < rect2->y || rect1->y > rect2->y + rect2->h){
        return false;
    }
    return true;
}

// Collision à gauche
bool collision_left(SDL_Rect* rect1, SDL_Rect* rect2) {
    if (rect1->x < rect2->x + rect2->w && rect1->x + rect1->w > rect2->x + rect2->w && rect1->y < rect2->y + rect2->h && rect1->y + rect1->h > rect2->y) {
        return true;
    }
    return false;
}

// Collision à droite
bool collision_right(SDL_Rect* rect1, SDL_Rect* rect2) {
    if (rect1->x + rect1->w > rect2->x && rect1->x < rect2->x && rect1->y < rect2->y + rect2->h && rect1->y + rect1->h > rect2->y) {
        return true;
    }
    return false;
}
