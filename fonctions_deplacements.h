#ifndef FONCTIONS_DEPLACEMENTS_H
#define FONCTION_DEPLACEMENTS_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stdio.h>



int deplacement_en_x_avant(int mvt);
int deplacement_en_y_avant(int mvt);
int deplacement_en_x_arriere(int mvt);
int deplacement_en_y_arriere(int mvt);
int deplacement_x_mob_volant(int cpt);
int deplacement_y_mob_volant(int cpt);
int deplacement_x_mob_sol_avant(int cpt);
int deplacement_y_mob_sol_avant(int cpt);
int deplacement_x_mob_sol_arriere(int cpt);
int deplacement_y_mob_sol_arriere(int cpt);


#endif
