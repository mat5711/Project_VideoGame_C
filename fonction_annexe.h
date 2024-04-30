#ifndef FONCTION_ANNEXE_H
#define FONCTION_ANNEXE_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>

int init_SDL (void);
int init_window_renderer(SDL_Window **window, SDL_Renderer **renderer);
int img_init(void);
int boutton (int xpos,int ypos,int x1,int y1,int x2,int y2);SDL_Texture* load_texture(SDL_Renderer *renderer, const char *path);
SDL_Texture* load_texture(SDL_Renderer *renderer, const char *path);

int collision(SDL_Rect* rect1, SDL_Rect* rect2); //renvoie 0 si pas de collision 1 si collision gauche 2 si collision droite 3 si collision haut 4 si collision bas


#endif