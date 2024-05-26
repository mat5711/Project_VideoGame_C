#include "compteur_piece.h"

int compteur_piece_x(int cpt){
    if (cpt == 0){
        return 0;
    }
    else if (cpt == 1){
        return 150;
    }
    else if (cpt == 2){
        return 0;
    }
    else if (cpt == 3){
        return 150;
    }
    return 0;
}

int compteur_piece_y(int cpt){
    if (cpt == 0){
        return 0;
    }
    else if (cpt == 1){
        return 0;
    }
    else if (cpt == 2){
        return 100;
    }
    else if (cpt == 3){
        return 100;
    }
    return 0;
}
