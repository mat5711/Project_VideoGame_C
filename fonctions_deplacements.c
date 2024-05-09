#include "fonctions_deplacements.h"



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
    else{ // on ne devrait jamais arriver ici normalement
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



int deplacement_x_mob_volant(int cpt){
    if (cpt%4 == 1){
        return 0;
    }
    else if (cpt%4 == 2){
        return 100;
    }
    else if (cpt%4 == 3){
        return 0;
    }
    else if (cpt%4 == 0){
        return 100;
    }
    else{ // on ne devrait jamais arriver ici normalement
        return 0;
    }
}



int deplacement_y_mob_volant(int cpt){
    if (cpt%4 == 1){
        return 0;
    }
    else if (cpt%4 == 2){
        return 0;
    }
    else if (cpt%4 == 3){
        return 100;
    }
    else if (cpt%4 == 0){
        return 100;
    }
    else{ // on ne devrait jamais arriver ici normalement
        return 0;
    }
}


int deplacement_x_mob_sol_avant(int cpt){
    if (cpt%4 == 1){
        return 0;
    }
    else if (cpt%4 == 2){
        return 100;
    }
    else if (cpt%4 == 3){
        return 200;
    }
    else if (cpt%4 == 0){
        return 0;
    }
    else{ // on ne devrait jamais arriver ici normalement
        return 0;
    }
}


int deplacement_y_mob_sol_avant(int cpt){
    if (cpt%4 == 1){
        return 0;
    }
    else if (cpt%4 == 2){
        return 0;
    }
    else if (cpt%4 == 3){
        return 0;
    }
    else if (cpt%4 == 0){
        return 100;
    }
    else{ // on ne devrait jamais arriver ici normalement
        return 0;
    }
}

int deplacement_x_mob_sol_arriere(int cpt){
    if (cpt%4 == 1){
        return 100;
    }
    else if (cpt%4 == 2){
        return 200;
    }
    else if (cpt%4 == 3){
        return 0;
    }
    else if (cpt%4 == 0){
        return 100;
    }
    else{ // on ne devrait jamais arriver ici normalement
        return 0;
    }
}


int deplacement_y_mob_sol_arriere(int cpt){
    if (cpt%4 == 1){
        return 100;
    }
    else if (cpt%4 == 2){
        return 100;
    }
    else if (cpt%4 == 3){
        return 200;
    }
    else if (cpt%4 == 0){
        return 200;
    }
    else{ // on ne devrait jamais arriver ici normalement
        return 0;
    }
}


