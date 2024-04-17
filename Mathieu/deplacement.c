#include "deplacement.h"


int deplacement_en_x_avant(int mvt){
    if (mvt%8 == 1){
        return 0;
    }
    else if (mvt%8 == 2){
        return 70;
    }
    else if (mvt%8 == 3){
        return 140;
    }
    else if (mvt%8 == 4){
        return 210;
    }
    else if (mvt%8 == 5){
        return 0;
    }
    else if (mvt%8 == 6){
        return 70;
    }
    else if (mvt%8 == 7){
        return 140;
    }
    else if (mvt%8 == 0){
        return 210;
    }
    else{
        return 0;
    }
}


int deplacement_en_y_avant(int mvt){
    if (mvt%8 == 1){
        return 0;
    }
    else if (mvt%8 == 2){
        return 0;
    }
    else if (mvt%8 == 3){
        return 0;
    }
    else if (mvt%8 == 4){
        return 0;
    }
    else if (mvt%8 == 5){
        return 70;
    }
    else if (mvt%8 == 6){
        return 70;
    }
    else if (mvt%8 == 7){
        return 70;
    }
    else if (mvt%8 == 0){
        return 70;
    }
    else{
        return 0;
    }
}


int deplacement_en_x_arriere(int mvt){
    if (mvt%8 == 1){
        return 0;
    }
    else if (mvt%8 == 2){
        return 70;
    }
    else if (mvt%8 == 3){
        return 140;
    }
    else if (mvt%8 == 4){
        return 210;
    }
    else if (mvt%8 == 5){
        return 0;
    }
    else if (mvt%8 == 6){
        return 70;
    }
    else if (mvt%8 == 7){
        return 140;
    }
    else if (mvt%8 == 0){
        return 210;
    }
    else{
        return 0;
    }
}

int deplacement_en_y_arriere(int mvt){
    if (mvt%8 == 1){
        return 140;
    }
    else if (mvt%8 == 2){
        return 140;
    }
    else if (mvt%8 == 3){
        return 140;
    }
    else if (mvt%8 == 4){
        return 140;
    }
    else if (mvt%8 == 5){
        return 210;
    }
    else if (mvt%8 == 6){
        return 210;
    }
    else if (mvt%8 == 7){
        return 210;
    }
    else if (mvt%8 == 0){
        return 210;
    }
    else{
        return 0;
    }
}