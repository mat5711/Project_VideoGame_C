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

int deplacement_en_x_avant(int mvt);

int deplacement_en_y_avant(int mvt);

int deplacement_en_x_arriere(int mvt);

int deplacement_en_y_arriere(int mvt);

bool collision(SDL_Rect* rect1, SDL_Rect* rect2);

bool collision_left(SDL_Rect* rect1, SDL_Rect* rect2);

bool collision_right(SDL_Rect* rect1, SDL_Rect* rect2);

#endif