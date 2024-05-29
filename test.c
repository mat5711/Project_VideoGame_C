#include "fonction_annexe.h"
#include "fonctions_deplacements.h"
#include "compteur_piece.h"
#include <assert.h>


int main(){
    int result_init_SDL = init_SDL();
    if (result_init_SDL == 0) {
        printf("init_SDL reussi\n");
        assert(result_init_SDL == 0);
    } else {
        printf("init_SDL echoue\n");
        assert(result_init_SDL == 0);
    }

    int result_boutton = boutton(2, 2, 0, 0, 4, 4);
    if (result_boutton == 0) {
        printf("result_boutton reussi\n");
        assert(result_boutton == 0);
    } else {
        assert(result_boutton == 0);
    }

    int reslut_collision_fausse = boutton(8, 8, 0, 0, 4, 4);
    if (reslut_collision_fausse == -1) {
        printf("reslut_collision_fausse reussi\n");
        assert(reslut_collision_fausse == -1);
    } else {
        printf("reslut_collision_fausse echoue\n");
        assert(reslut_collision_fausse == -1);
    }

    SDL_Rect rect1 = {0, 0, 100, 100};
    SDL_Rect rect2 = {50, 50, 100, 100};
    int result_collision1 = collision(&rect1, &rect2);
    if(result_collision1 == 0){
        printf("result_collision1 reussi\n");
        assert(result_collision1 == 0);
    } else {
        printf("result_collision1 echoue\n");
        assert(result_collision1 == 0);
    }
    SDL_Rect rect3 = {200, 200, 100, 100};
    int result_collision2 = collision(&rect1, &rect3);
    if(result_collision2 == 0){
        printf("result_collision2 reussi\n");
        assert(result_collision2 == 0);
    } else {
        printf("result_collision2 echoue\n");
        assert(result_collision2 == 0);
    }

    int result_deplacement_en_x_avant1 = deplacement_en_x_avant(1);
    if(result_deplacement_en_x_avant1 == 0){
        printf("result_deplacement_en_x_avant1 reussi\n");
        assert(result_deplacement_en_x_avant1 == 0);
    } else {
        printf("result_deplacement_en_x_avant1 echoue\n");
        assert(result_deplacement_en_x_avant1 == 0);
    }

    int result_deplacement_en_y_avant1 = deplacement_en_y_avant(1);
    if(result_deplacement_en_y_avant1 == 0){
        printf("result_deplacement_en_y_avant1 reussi\n");
        assert(result_deplacement_en_y_avant1 == 0);
    } else {
        printf("result_deplacement_en_y_avant1 echoue\n");
        assert(result_deplacement_en_y_avant1 == 0);
    }

    int result_deplacement_en_x_avant2 = deplacement_en_x_avant(2);
    if(result_deplacement_en_x_avant2 == 100){
        printf("result_deplacement_en_x_avant2 reussi\n");
        assert(result_deplacement_en_x_avant2 == 100);
    } else {
        printf("result_deplacement_en_x_avant2 echoue\n");
        assert(result_deplacement_en_x_avant2 == 0);
    }

    int result_deplacement_en_y_avant2 = deplacement_en_y_avant(2); 
    if(result_deplacement_en_y_avant2 == 0){
        printf("result_deplacement_en_y_avant2 reussi\n");
        assert(result_deplacement_en_y_avant2 == 0);
    } else {
        printf("result_deplacement_en_y_avant2 echoue\n");
        assert(result_deplacement_en_y_avant2 == 0);
    }

    int result_deplacement_x_mob_volant= deplacement_x_mob_volant(1);
    if(result_deplacement_x_mob_volant == 0){
        printf("result_deplacement_x_mob_volant reussi\n");
        assert(result_deplacement_x_mob_volant == 0);
    } else {
        printf("result_deplacement_x_mob_volant echoue\n");
        assert(result_deplacement_x_mob_volant == 0);
    }

    int result_deplacement_y_mob_volant= deplacement_y_mob_volant(1);
    if(result_deplacement_y_mob_volant == 0){
        printf("result_deplacement_y_mob_volant reussi\n");
        assert(result_deplacement_y_mob_volant == 0);
    } else {
        printf("result_deplacement_y_mob_volant echoue\n");
        assert(result_deplacement_y_mob_volant == 0);
    }

    int result_deplacement_x_mob_sol_avant = deplacement_x_mob_sol_avant(1);
    if(result_deplacement_x_mob_sol_avant == 0){
        printf("result_deplacement_x_mob_sol_avant reussi\n");
        assert(result_deplacement_x_mob_sol_avant == 0);
    } else {
        printf("result_deplacement_x_mob_sol_avant echoue\n");
        assert(result_deplacement_x_mob_sol_avant == 0);
    }

    int result_deplacement_y_mob_sol_avant = deplacement_y_mob_sol_avant(1);
    if(result_deplacement_y_mob_sol_avant == 0){
        printf("result_deplacement_y_mob_sol_avant reussi\n");
        assert(result_deplacement_y_mob_sol_avant == 0);
    } else {
        printf("result_deplacement_y_mob_sol_avant echoue\n");
        assert(result_deplacement_y_mob_sol_avant == 0);
    }

    int result_compteur_piece_x = compteur_piece_x(0);
    if(result_compteur_piece_x == 0){
        printf("result_compteur_piece_x reussi\n");
        assert(result_compteur_piece_x == 0);
    } else {
        printf("result_compteur_piece_x echoue\n");
        assert(result_compteur_piece_x == 0);
    }

    int result_compteur_piece_y = compteur_piece_y(1);
    if(result_compteur_piece_y == 0){
        printf("result_compteur_piece_y reussi\n");
        assert(result_compteur_piece_y == 0);
    } else {
        printf("result_compteur_piece_y echoue\n");
        assert(result_compteur_piece_y == 0);
    }
    return 0;
}