#include <SDL2/SDL.h>
#include <stdlib.h>
#include <SDL2/SDL_image.h>
#include <stdlib.h>
#include <stdio.h>
#include <SDL2/SDL_mixer.h>
#include "fonction_annexe.h"
#include "main.h"
#include "fonctions_deplacements.h"
#include "compteur_piece.h"




SDL_Rect name_dst = {450, 100, 600,200 };
SDL_Rect button_play_dst = {400, 330, 700, 466};
SDL_Rect button_quit_dst = {1310, 770, 120, 120 };


SDL_Rect button_niveau1_dst= {100, 350, 600,200 };
SDL_Rect button_niveau2_dst= {800, 350, 600,200 };
SDL_Rect button_niveau3_dst= {100, 650, 600,200 };
SDL_Rect button_niveau4_dst= {800, 650, 600,200 };
SDL_Rect go_back_boutton_dst = {1430, 870, 50,50 };
SDL_Rect dst_idfiche = {80, 80, 1500-160, 960-160};

extern const int screen_width,scren_height; //taille de la fenetre

SDL_Rect dst_perso = {1500/2-135, 600, 200, 200}; // correspond au coordonnées en (x,y) du perso sur la map et de sa taille (largeur, hauteur)

Mix_Music *bgMusic =NULL;

int main(int argc, char *argv[]){

    int *List_x_jump_avant = NULL;
    int *List_y_jump_avant = NULL;
    List_x_jump_avant = (int*)malloc(9*sizeof(int));
    List_y_jump_avant = (int*)malloc(9*sizeof(int));
    *List_x_jump_avant = 300;
    *(List_x_jump_avant+1) = 400;
    *(List_x_jump_avant+2) = 400;
    *(List_x_jump_avant+3) = 0;
    *(List_x_jump_avant+4) = 0;
    *(List_x_jump_avant+5) = 0;
    *(List_x_jump_avant+6) = 0;
    *(List_x_jump_avant+7) = 100;

    *List_y_jump_avant = 300;
    *(List_y_jump_avant+1) = 300;
    *(List_y_jump_avant+2) = 300;
    *(List_y_jump_avant+3) = 400;
    *(List_y_jump_avant+4) = 400;
    *(List_y_jump_avant+5) = 400;
    *(List_y_jump_avant+6) = 400;
    *(List_y_jump_avant+7) = 400;



    int *List_x_jump_arriere = NULL;
    int *List_y_jump_arriere = NULL;
    List_x_jump_arriere = (int*)malloc(9*sizeof(int));
    List_y_jump_arriere = (int*)malloc(9*sizeof(int));
    *List_x_jump_arriere = 200;
    *(List_x_jump_arriere+1) = 300;
    *(List_x_jump_arriere+2) = 300;
    *(List_x_jump_arriere+3) = 400;
    *(List_x_jump_arriere+4) = 400;
    *(List_x_jump_arriere+5) = 400;
    *(List_x_jump_arriere+6) = 400;
    *(List_x_jump_arriere+7) = 0;
    *List_y_jump_arriere = 400;
    *(List_y_jump_arriere+1) = 400;
    *(List_y_jump_arriere+2) = 400;
    *(List_y_jump_arriere+3) = 400;
    *(List_y_jump_arriere+4) = 400;
    *(List_y_jump_arriere+5) = 400;
    *(List_y_jump_arriere+6) = 400;
    *(List_y_jump_arriere+7) = 500;
    int jump_status = 0; // vaut 1 si le perso saute
    int j = 0;
    int jump_avant_arriere = 0; //vaut 1 si le saut est vers l'avant et 2 si le saut est en arriere
    int en_chute = 0; //vaut 1 si le perso est en chute et 0 sinon


    int attaque_status = 0; //vaut 1 si le perso attaque
    int attaque_avant_arriere = 0; //vaut 1 si l'attaque est vers l'avant et 2 si l'attaque est en arriere
    int attaque = 0;
    int *List_x_attaque_avant = NULL;
    int *List_x_attaque_arriere = NULL;
    int *List_y_attaque_avant = NULL;
    int *List_y_attaque_arriere = NULL;
    List_x_attaque_avant = (int*)malloc(6*sizeof(int));
    List_y_attaque_avant = (int*)malloc(6*sizeof(int));
    List_x_attaque_arriere = (int*)malloc(6*sizeof(int));
    List_y_attaque_arriere = (int*)malloc(6*sizeof(int));

    *List_x_attaque_avant = 100;
    *(List_x_attaque_avant+1) = 200;
    *(List_x_attaque_avant+2) = 300;
    *(List_x_attaque_avant+3) = 400;
    *(List_x_attaque_avant+4) = 0;
    *(List_x_attaque_avant+5) = 100;
    *List_y_attaque_avant = 500;
    *(List_y_attaque_avant+1) = 500;
    *(List_y_attaque_avant+2) = 500;
    *(List_y_attaque_avant+3) = 500;
    *(List_y_attaque_avant+4) = 600;
    *(List_y_attaque_avant+5) = 600;

    *List_x_attaque_arriere = 200;
    *(List_x_attaque_arriere+1) = 300;
    *(List_x_attaque_arriere+2) = 400;
    *(List_x_attaque_arriere+3) = 0;
    *(List_x_attaque_arriere+4) = 100;
    *(List_x_attaque_arriere+5) = 200;
    *List_y_attaque_arriere = 600;
    *(List_y_attaque_arriere+1) = 600;
    *(List_y_attaque_arriere+2) = 600;
    *(List_y_attaque_arriere+3) = 700;
    *(List_y_attaque_arriere+4) = 700;
    *(List_y_attaque_arriere+5) = 700;

    int affiche = 0; //variable permettant de on se trouve a sur quel page 0 = menu|1 = choix du niveau|3=fiche technique 
    int fond = 0; //variable permettant de savoir si on est sur le fond de la page 0 = plage | 1 = bar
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


    if (SDL_Init(SDL_INIT_AUDIO) != 0) { //initialise le son
        goto Quit;
    }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) != 0) {
        goto Quit;
    }

    Mix_Music *bgMusic = Mix_LoadMUS("static/musique/musique_jeu.mp3"); //charge la musique
    if (bgMusic == NULL) {
        printf("Failed to load background music! SDL_mixer Error: %s\n", Mix_GetError());
        return 1;
    }

    if (Mix_PlayMusic(bgMusic, -1) != 0) {  // -1 pour jouer en boucle la musique
        goto Quit;
    }


    SDL_Texture* tex_fond_menu = load_texture(renderer, "static/fond_menu.png");
    SDL_Texture* tex_fond_button_play = load_texture(renderer, "static/bouton_start.png");
    SDL_Texture* tex_button_quit = load_texture(renderer,"static/exit_button.png");
    SDL_Texture* tex_image_jeu = load_texture(renderer, "static/PP2I_logo.png");
    SDL_Texture* tex_plage = load_texture(renderer, "static/plage__1___1_.jpg");
    SDL_Texture* tex_bar = load_texture(renderer, "static/bar1.jpg");
    SDL_Texture* tex_button_niveau3 = load_texture(renderer, "static/niveau3.png");
    SDL_Texture* tex_button_niveau4 = load_texture(renderer, "static/niveau4.png");
    SDL_Texture* tex_go_back_boutton = load_texture(renderer, "static/bouton_retour_arriere.png");


    SDL_Surface* nb_map_surface_plage = IMG_Load("static/Niveaux/niveau_final_plage.png"); //cette surface va permettre de gérer les collisions en regardant directement les pixels de la map
    Uint32* pixels_plage = (Uint32*)nb_map_surface_plage->pixels;

    SDL_Surface* nb_map_surface_bar = IMG_Load("static/Niveaux/niveau_final_bar.png"); //cette surface va permettre de gérer les collisions en regardant directement les pixels de la map
    Uint32* pixels_bar = (Uint32*)nb_map_surface_bar->pixels;

    SDL_Surface* fiche_identite_perso = IMG_Load("static/fiche_identite.png");
    SDL_Texture* tex_idfiche = SDL_CreateTextureFromSurface(renderer, fiche_identite_perso);
    SDL_FreeSurface(fiche_identite_perso);

    SDL_Surface* map_coloriee_plage = IMG_Load("static/Niveaux/niveau_final_plage_transp.png");
    SDL_Texture* tex_map_coloriee_plage = SDL_CreateTextureFromSurface(renderer, map_coloriee_plage);
    SDL_FreeSurface(map_coloriee_plage);

    SDL_Surface* map_coloriee_bar = IMG_Load("static/Niveaux/niveau_final_bar_transp.png");
    SDL_Texture* tex_map_coloriee_bar = SDL_CreateTextureFromSurface(renderer, map_coloriee_bar);
    SDL_FreeSurface(map_coloriee_bar);


    int xpos_map = 10300;

    SDL_Surface* tmp = IMG_Load("static/Personnages/base.png");
    SDL_Texture* perso_texture = SDL_CreateTextureFromSurface(renderer, tmp);
    SDL_FreeSurface(tmp);

    SDL_Surface* tmp1 = IMG_Load("static/Personnages/mathieu.png");
    SDL_Texture* perso_texture_mathieu = SDL_CreateTextureFromSurface(renderer, tmp1);
    SDL_FreeSurface(tmp1);

    SDL_Surface* tmp2 = IMG_Load("static/Personnages/manu.png");
    SDL_Texture* perso_texture_manu = SDL_CreateTextureFromSurface(renderer, tmp2);
    SDL_FreeSurface(tmp2);

    SDL_Surface* tmp3 = IMG_Load("static/Personnages/ingrid.png");
    SDL_Texture* perso_texture_ingrid = SDL_CreateTextureFromSurface(renderer, tmp3);
    SDL_FreeSurface(tmp3);

    SDL_Surface* tmp4 = IMG_Load("static/Personnages/thomas.png");
    SDL_Texture* perso_texture_thomas = SDL_CreateTextureFromSurface(renderer, tmp4);
    SDL_FreeSurface(tmp4);


    perso_texture = perso_texture_mathieu; //on met le perso de base sur mathieu


    //piece :
        //sprite compteur piece
    SDL_Surface* piece_surface = IMG_Load("static/piece/sprite_piece.png");
    SDL_Texture* texture_piece_cpt = SDL_CreateTextureFromSurface(renderer, piece_surface);
    SDL_FreeSurface(piece_surface);
    SDL_Rect src_piece = {0, 0, 150, 100}; // pour prendre la bonne frame dans le sprite
    SDL_Rect dst_piece = {0, 0, 150, 100}; // ATTENTION : représente le compteur de piece
        //texture piece à poser sur la map
    SDL_Surface* piece_surface_map = IMG_Load("static/piece/piece_transparent.png");
    SDL_Texture* texture_piece_map = SDL_CreateTextureFromSurface(renderer, piece_surface_map);
    SDL_FreeSurface(piece_surface_map);
    SDL_Rect dst_piece_map = {900, 704, 35, 35}; // on a un seul destination pour afficher la pièce, car on change les coordonnées à chaque fois dans chaque if de chaque pièce
    int piece1 = 1; //vaut 1 si la pièce est présente et 0 sinon, permet donc de faire disparaitre la pièce
    int piece2 = 1; //vaut 1 si la pièce est présente et 0 sinon, permet donc de faire disparaitre la pièce
    int piece3 = 1; //vaut 1 si la pièce est présente et 0 sinon, permet donc de faire disparaitre la pièce
    int compteur_piece = 0; //compteur du nombre de pieces collectées

    //MOB : 
        //variable utile POUR TOUS LES MOBS
    int compteur_position_perso = 0; // Pour faire en sorte que le mob se déplace avec la map

        //mobs volants
    SDL_Surface* img_mob_volant = IMG_Load("static/Mobs/ballon.png");
    SDL_Texture* texture_mob_volant = SDL_CreateTextureFromSurface(renderer, img_mob_volant);
    SDL_FreeSurface(img_mob_volant);
    SDL_Surface* img_mob_volant_bar = IMG_Load("static/Mobs/verre.png");
    SDL_Texture* texture_mob_volant_bar = SDL_CreateTextureFromSurface(renderer, img_mob_volant_bar);
    SDL_FreeSurface(img_mob_volant_bar);

    int x_mob_volant = 0;
    int y_mob_volant = 0;
    int compteur_volant = 1; // gere le sprite du mob volant, equivalent de mouvement_avant ou mouvement_arriere pour le joueur
    SDL_Rect src_mob_volant = {0, 0, 100, 100}; //Rappel : correspond à la partie du sprite que l'on veut afficher
    SDL_Rect dst_mob_volant = {0, 0, 100, 100}; //Rappel : correspond à l'endroit sur la map où l'on affiche src_mob_volant
    int hauteur_mob_volant = 0; //Pour faire varier la hauteur du mob volant, va de 0 à 300 (on enlève cette hauteur à la position initiale du mob volant)
    int vers_le_haut = 1; // vaut 0 si le mob est en train de descendre et 1 si le mob est en train de monter
    int mob_volant = 1; //vaut 1 si le mob est présent et 0 sinon, permet donc de 'tuer' le mob
    int hauteur_mob_volant2 = 250; //pour faire varier la hauteur du mob, varie entre 0 et 300  
    int vers_le_haut2 = 0; //ce mob commence donc par descendre
    int mob_volant2 = 1; //vaut 1 si le mob est présent et 0 sinon, permet donc de 'tuer' le mob
    int hauteur_mob_volant3 = 200;
    int vers_le_haut3 = 1;
    int mob_volant3 = 1;

    SDL_Rect dst_mob_volant_collision = {0, 0, 100, 85}; //hitbox du mob volant, on n'affiche pas ce rectangle, on le prend simplement plus petit pour réduire la hitbox quand on test les collisions avec les mobs volants
            //on utilise ce même rectangle POUR TOUS LES MOBS VOLANTS, on modifie directement les coordonnées en x et y directement dans chaque if de chaque mob volant   
        //fin mobs volants


        //mob sol
    int mob_sol = 1; //vaut 1 si le mob est présent et 0 sinon, permet donc de 'tuer' le mob
    SDL_Surface* img_mob_sol = IMG_Load("static/Mobs/crabe.png");
    SDL_Texture* texture_mob_sol = SDL_CreateTextureFromSurface(renderer, img_mob_sol);
    SDL_FreeSurface(img_mob_sol);
    SDL_Surface* img_mob_sol_bar = IMG_Load("static/Mobs/bouteille.png");
    SDL_Texture* texture_mob_sol_bar = SDL_CreateTextureFromSurface(renderer, img_mob_sol_bar);
    SDL_FreeSurface(img_mob_sol_bar);

    SDL_Rect dst_mob_sol_collision = {0, 0 , 10, 70};

    int x_mob_sol = 0;
    int y_mob_sol = 0;
    int mouvement_sol_avant = 0; //gère le sprite, équivalent de mouvement_avant pour le perso
    int mouvement_sol_arriere = 0; //gère le sprite, équivalent de mouvement_arriere pour le perso
    SDL_Rect src_mob_sol = {0, 0, 100, 100};    
    SDL_Rect dst_mob_sol = {0, 652, 150, 150};
    int position_mob_sol = 0; //pour faire marcher le mob. Varie entre 0 et 200
    int vers_gauche = 1;
    //fin MOB


    SDL_Event event; 
    int running = 1 ;

    int mouvement_avant = 0; //gère le sprite 
    int x = 0; // Position en x du sprite, vaut 0 de base pour afficher la première sprite au début du jeu
    int y = 0; // Position en y du sprite, vaut 0 de base pour afficher la première sprite au début du jeu
    int mouvement_arriere = 0;

    bool collision_mur_gauche = false; //vaut true si le perso touche un mur
    bool collision_mur_droit = false; //vaut true si le perso touche un mur


    const Uint8 *state = SDL_GetKeyboardState(NULL);

    bool collision_plafond = false; //vaut true si le perso touche le plafond
    bool collision_sol = true; //vaut true si le perso touche le sol

    int perso = 1; //variable permettant de savoir quel perso est selectionné 1 = mathieu | 2 = ingrid | 3 = manu | 4 = thomas
    int mort = 0; //variable permettant de savoir si le perso est mort 0 = non | 1 = oui
    int nb_mort = 0; //variable permettant de savoir combien de fois le perso est mort
    int idfiche = 0;


    SDL_Surface* game_over = IMG_Load("static/game_over.png");
    SDL_Texture* tex_game_over = SDL_CreateTextureFromSurface(renderer, game_over);
    SDL_FreeSurface(game_over);

    SDL_Surface* win_screen = IMG_Load("static/level_finished.png");
    SDL_Texture* tex_win_screen = SDL_CreateTextureFromSurface(renderer, win_screen);
    SDL_FreeSurface(win_screen);

    while (running) {  //boucle d'evenement
        while (SDL_PollEvent(&event) != 0) {  //recupere les evenements
            idfiche = 0;
            if (event.type == SDL_QUIT) { // appui sur la croix de la fenêtre
                running = 0;
            }

            else if (event.type == SDL_KEYDOWN && affiche == 3) { //événements du clavier QUAND on est en jeu
                switch (event.key.keysym.sym) { //recupere les evenements du clavier
                    case SDLK_ESCAPE:   //appuyer sur echap 
                        running = 0;
                        break;
                    case SDLK_a: //touche a
                        perso=1;
                        perso_texture = perso_texture_mathieu;
                        break;
                    case SDLK_z: //touche z
                        perso=2;
                        perso_texture = perso_texture_ingrid;
                        break;
                    case SDLK_e: //touche e
                        perso=3;
                        perso_texture = perso_texture_manu;
                        break;
                    case SDLK_r: //touche r
                        perso=4;
                        perso_texture = perso_texture_thomas;
                        break;
                    case SDLK_x: //touche x
                        attaque_status = 1;
                        if (mouvement_arriere == 0){
                            attaque_avant_arriere = 1;
                        }
                        else {
                            attaque_avant_arriere = 2;
                        }
                        break;
                    case SDLK_TAB: //touche tab
                        idfiche = 1;
                        break;
                        
                    
                }    
            }
            else if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) { //recupere les evenements du clavier
                    case SDLK_ESCAPE:   //appuyer sur echap 
                        running = 0;
                        break;
                }
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN){ //recupere les evenements de la souris
                switch (event.type){ //recupere les evenements de la souris
                    case SDL_MOUSEBUTTONDOWN: //deplacement de la souris 
                        if ( affiche == 0 && 0 == boutton(event.motion.x,event.motion.y,button_quit_dst.x,button_quit_dst.y,button_quit_dst.x+button_quit_dst.w,button_quit_dst.y+button_quit_dst.h)){
                            running = 0;
                        }
                        if ( affiche == 0 && 0 == boutton(event.motion.x,event.motion.y,button_play_dst.x,button_play_dst.y,button_play_dst.x+button_play_dst.w,button_play_dst.y+button_play_dst.h)){
                        affiche = 1;  
                        }
                        else if ( affiche == 1 && 0 == boutton(event.motion.x,event.motion.y,go_back_boutton_dst.x,go_back_boutton_dst.y,go_back_boutton_dst.x+go_back_boutton_dst.w,go_back_boutton_dst.y+go_back_boutton_dst.h)){
                        affiche = 0;                
                        }
                        else if ( affiche == 1 && 0 == boutton(event.motion.x,event.motion.y,button_niveau1_dst.x,button_niveau1_dst.y,button_niveau1_dst.x+button_niveau1_dst.w,button_niveau1_dst.y+button_niveau1_dst.h)){
                        affiche = 3;
                        fond = 0;   
                        }
                        else if (affiche == 1 && 0 == boutton(event.motion.x,event.motion.y,button_niveau2_dst.x,button_niveau2_dst.y,button_niveau2_dst.x+button_niveau2_dst.w,button_niveau2_dst.y+button_niveau2_dst.h)){
                        affiche = 3; 
                        fond = 1;                                              
                        }
                }
            }
        } //fin de la boucle d'evenement

        SDL_RenderClear(renderer);



        if (event.type == SDL_KEYUP) {
            mouvement_arriere = 0;
            mouvement_avant = 0;
            switch (event.key.keysym.sym) {
            case SDLK_TAB:
                idfiche = 0;
                break;  
            }   
        }

        if (affiche == 0){
            SDL_RenderCopy(renderer, tex_fond_menu, NULL, NULL);
            SDL_RenderCopy(renderer, tex_image_jeu, NULL, &name_dst);
            SDL_RenderCopy(renderer, tex_button_quit, NULL, &button_quit_dst);
            SDL_RenderCopy(renderer, tex_fond_button_play, NULL, &button_play_dst);
        }
        if(affiche == 1){
            SDL_RenderCopy(renderer, tex_fond_menu, NULL, NULL);
            SDL_RenderCopy(renderer, tex_image_jeu, NULL, &name_dst);
            SDL_RenderCopy(renderer, tex_plage, NULL, &button_niveau1_dst);
            SDL_RenderCopy(renderer, tex_bar, NULL, &button_niveau2_dst);
            SDL_RenderCopy(renderer, tex_button_niveau3, NULL, &button_niveau3_dst);
            SDL_RenderCopy(renderer, tex_button_niveau4, NULL, &button_niveau4_dst);
            SDL_RenderCopy(renderer, tex_go_back_boutton, NULL, &go_back_boutton_dst);
            }
        if (fond == 0 && affiche == 3){
            SDL_Rect map_src = {xpos_map, 0, 1500, 960};

            SDL_RenderCopy(renderer, tex_plage, NULL, NULL);
            SDL_RenderCopy(renderer, tex_map_coloriee_plage, &map_src, NULL);


        }
        if (fond == 1 && affiche == 3){
            SDL_Rect map_src = {xpos_map, 0, 1500, 960};

            SDL_RenderCopy(renderer, tex_bar, NULL, NULL);
            SDL_RenderCopy(renderer, tex_map_coloriee_bar, &map_src, NULL);

            
        }





        if (affiche == 3 && fond == 0){


            collision_mur_gauche = false;
            for (int y = dst_perso.y+10; y < dst_perso.y + dst_perso.h-46; y++) { //parcours les pixels_plage de la hitbox du perso en y
                int x = dst_perso.x +xpos_map+50;  // coordonnée x du coté gauche de la hitbox
                Uint32 pixel = pixels_plage[y * nb_map_surface_plage->w + x]; //recupere la couleur du pixel

                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_plage->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r==1 && g==1 && b==1){
                    collision_mur_gauche = true;
                }    
            }
            collision_mur_droit = false;
            for (int y = dst_perso.y+10; y < dst_perso.y + dst_perso.h-46; y++) { //parcours les pixels_plage de la hitbox du perso en y
                int x = dst_perso.x + dst_perso.w +xpos_map-50;  // coordonnée x du coté droit de la hitbox
                Uint32 pixel = pixels_plage[y * nb_map_surface_plage->w + x]; //recupere la couleur du pixel

                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_plage->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r==1 && g==1 && b==1){
                    collision_mur_droit = true; 
                }
            }
            
            collision_sol = false;
            for (int x = dst_perso.x+xpos_map+95; x < dst_perso.x + dst_perso.w+xpos_map-95; x++) { //parcours les pixels_plage de la hitbox du perso en x
                int y = dst_perso.y + dst_perso.h-46;  // y coordinate of the top side
                Uint32 pixel = pixels_plage[y * nb_map_surface_plage->w + x]; //recupere la couleur du pixel
                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_plage->format, &r, &g, &b);  //recupere les valeurs r,g,b du pixel
                if (r==1 && g==1 && b==1){
                    collision_sol = true;
                }            
            }

            //meurt si il y a des pics a droite
            for (int y = dst_perso.y; y < dst_perso.y + dst_perso.h-47; y++) { //parcours les pixels_plage de la hitbox du perso en y
                int x = dst_perso.x +xpos_map+50;  // coordonnée x du coté gauche de la hitbox
                Uint32 pixel = pixels_plage[y * nb_map_surface_plage->w + x]; //recupere la couleur du pixel

                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_plage->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r == 100 && g == 193 && b ==73 && perso == 1) { // Vérifie si le pixel est bleu
                    mort = 1;
                }
                else if (r == 198 && g == 80 && b == 68 && perso == 3){
                    mort = 1;
                }
                else if (r == 193 && g == 171 && b == 73 && perso == 4){
                    mort = 1;
                }
                else if (r == 62 && g == 62 && b == 204 && perso == 2){
                    mort = 1;
                }       
            }
            //meurt si il y a des pics a gauche
            for (int y = dst_perso.y; y < dst_perso.y + dst_perso.h-46; y++) { //parcours les pixels_plage de la hitbox du perso en y
                int x = dst_perso.x + dst_perso.w +xpos_map-50;  // x coordinate of the left side
                Uint32 pixel = pixels_plage[y * nb_map_surface_plage->w + x]; //recupere la couleur du pixel

                Uint8 r, g, b; //récupère les valeurs r,g,b du pixel
                SDL_GetRGB(pixel, nb_map_surface_plage->format, &r, &g, &b); //récupère les valeurs r,g,b du pixel
                if (r == 100 && g == 193 && b ==73 && perso == 1) { // Vérifie si le pixel est bleu
                    mort = 1;
                }
                else if (r == 198 && g == 80 && b == 68 && perso == 3){
                    mort = 1;
                }
                else if (r == 193 && g == 171 && b == 73 && perso == 4){
                    mort = 1;
                }
                else if (r == 62 && g == 62 && b == 204 && perso == 2){
                    mort = 1;
                }    
            }
            //meurt si il y a des pics en bas
            for (int x = dst_perso.x+xpos_map+95; x < dst_perso.x + dst_perso.w+xpos_map-95; x++) { //parcours les pixels_plage de la hitbox du perso en x
                int y = dst_perso.y + dst_perso.h-40;  // y coordinate of the top side
                Uint32 pixel = pixels_plage[y * nb_map_surface_plage->w + x]; //recupere la couleur du pixel
                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_plage->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r == 100 && g == 193 && b ==73 && perso == 1) { // Vérifie si le pixel est bleu
                    mort = 1;
                }
                else if (r == 198 && g == 80 && b == 68 && perso == 3){ // Vérifie si le pixel est 
                    mort = 1;
                }
                else if (r == 193 && g == 171 && b == 73 && perso == 4){ // Vérifie si le pixel est
                    mort = 1;
                }
                else if (r == 62 && g == 62 && b == 204&& perso == 2){ // Vérifie si le pixel est 
                    mort = 1;
                }            
            }
            for (int x = dst_perso.x+xpos_map+95; x < dst_perso.x + dst_perso.w+xpos_map-95; x++) { //parcours les pixels_plage de la hitbox du perso en x
                int y = dst_perso.y ;  // y coordinate of the top side
                Uint32 pixel = pixels_plage[y * nb_map_surface_plage->w + x]; //recupere la couleur du pixel
                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_plage->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r == 100 && g == 193 && b ==73 && perso == 1) { // Vérifie si le pixel est bleu
                    mort = 1;
                }
                else if (r == 198 && g == 80 && b ==68 && perso == 3){ // Vérifie si le pixel est 
                    mort = 1;
                }
                else if (r == 193 && g == 171 && b == 73 && perso == 4){ // Vérifie si le pixel est
                    mort = 1;
                }
                else if (r == 62 && g == 62 && b == 204&& perso == 2){ // Vérifie si le pixel est 
                    mort = 1;
                }            
            }

            //pieces
            src_piece.x = compteur_piece_x(compteur_piece);
            src_piece.y = compteur_piece_y(compteur_piece);
            SDL_RenderCopy(renderer, texture_piece_cpt, &src_piece, &dst_piece); // affiche le COMPTEUR de pièces en haut à gauche


            if (piece1 == 1){ //la pièce 1 n'a pas été récupéré
                dst_piece_map.x = 3800 - compteur_position_perso; //on fait bouger la pièce avec la map
                dst_piece_map.y = 704;
                if (collision(&dst_perso, &dst_piece_map) != 0){ //si le perso touche la pièce
                    piece1 = 0; //la pièce disparait
                    compteur_piece ++; //on incrémente le compteur de pièces
                }
                else{
                    SDL_RenderCopy(renderer, texture_piece_map, NULL, &dst_piece_map);
                }
            }


            if (piece2 == 1){ //la pièce 1 n'a pas été récupéré
                dst_piece_map.x = 2000 - compteur_position_perso; //on fait bouger la pièce avec la map
                dst_piece_map.y = 404;
                if (collision(&dst_perso, &dst_piece_map) != 0){ //si le perso touche la pièce
                    piece2 = 0; //la pièce disparait
                    compteur_piece ++; //on incrémente le compteur de pièces
                }
                else{
                    SDL_RenderCopy(renderer, texture_piece_map, NULL, &dst_piece_map);
                }
            }


            if (piece3 == 1){ //la pièce 1 n'a pas été récupéré
                dst_piece_map.x = 9500 - compteur_position_perso; //on fait bouger la pièce avec la map
                dst_piece_map.y = 404;
                if (collision(&dst_perso, &dst_piece_map) != 0){ //si le perso touche la pièce
                    piece3 = 0; //la pièce disparait
                    compteur_piece ++; //on incrémente le compteur de pièces
                }
                else{
                    SDL_RenderCopy(renderer, texture_piece_map, NULL, &dst_piece_map);
                }
            }

            //fin pieces


            // mob sol
            if (mob_sol == 1){
                dst_mob_sol.y = 205-50-5;
                dst_mob_sol.x = 4500 - position_mob_sol - compteur_position_perso;
                if (position_mob_sol <= 200 && vers_gauche == 1){
                    position_mob_sol += 10;
                    x_mob_sol = deplacement_x_mob_sol_arriere(mouvement_sol_arriere);
                    y_mob_sol = deplacement_y_mob_sol_arriere(mouvement_sol_arriere);
                    src_mob_sol.x = x_mob_sol;
                    src_mob_sol.y = y_mob_sol;
                    mouvement_sol_arriere ++;
                    mouvement_sol_avant = 0;
                }
                else if (position_mob_sol >= 0 && vers_gauche == 0){
                    position_mob_sol -= 10;
                    x_mob_sol = deplacement_x_mob_sol_avant(mouvement_sol_avant);
                    y_mob_sol = deplacement_y_mob_sol_avant(mouvement_sol_avant);
                    src_mob_sol.x = x_mob_sol;
                    src_mob_sol.y = y_mob_sol;
                    mouvement_sol_avant ++;
                    mouvement_sol_arriere = 0;
                }
                else if (vers_gauche == 1){
                    vers_gauche = 0;
                }
                else{
                    vers_gauche = 1;
                }
                
                
                SDL_RenderCopy(renderer, texture_mob_sol, &src_mob_sol, &dst_mob_sol);
                

                //collsion avec le mob sol et attaque
                if (collision(&dst_perso, &dst_mob_sol) != 0 && !attaque_status){
                    mort = 1;
                } 
                else if (attaque_status == 1 && collision(&dst_perso, &dst_mob_sol) != 0){
                    mob_sol=0;
                }
            } 
            //fin mob sol


            //mobs volants
            //ces 5 lignes doivent être EN DEHORS DES IF mob_volant == 1, car commun pour tous les mobs volants
            x_mob_volant = deplacement_x_mob_volant(compteur_volant);
            y_mob_volant = deplacement_y_mob_volant(compteur_volant);
            src_mob_volant.x = x_mob_volant;
            src_mob_volant.y = y_mob_volant;
            compteur_volant++;

            //1er mob volant
            if (mob_volant == 1){ //on regarde si le mob volant numéro 1 est en vie
                dst_mob_volant.x = 1100 - compteur_position_perso; // Pour que le mob volant reste sur LA MÊME ligne verticale quand le perso bouge
                dst_mob_volant.y = 960-350-hauteur_mob_volant;

                dst_mob_volant_collision.x = dst_mob_volant.x;
                dst_mob_volant_collision.y = dst_mob_volant.y-40; // COLLISION : on améliore la hit box du mob volant, SERT UNIQUEMENT POUR LA COLLISION
                
                if (hauteur_mob_volant < 300 && vers_le_haut == 1){
                    hauteur_mob_volant += 10;
                }
                else if (hauteur_mob_volant >= 0 && vers_le_haut == 0){
                    hauteur_mob_volant -= 10;
                }
                else if (vers_le_haut == 1){
                    vers_le_haut = 0;
                }
                else{
                    vers_le_haut = 1;
                }
                SDL_RenderCopy(renderer, texture_mob_volant, &src_mob_volant, &dst_mob_volant);
            
                //collision avec le mob volant et attaque
                if (collision(&dst_perso, &dst_mob_volant_collision) != 0 && !attaque_status){ //attention il n'y a pas de collision lorsque la fonction collision renvoie 0
                    mort = 1;
                } 
                else if (attaque_status == 1 && collision(&dst_perso, &dst_mob_volant_collision) != 0){
                    mob_volant=0;
                }
                    //fin mob volant 1
            }

                //2ème mob volant
            if (mob_volant2 == 1){ //on regarde si le mob volant numéro 2 est en vie
                dst_mob_volant.x = 2400 - compteur_position_perso;
                dst_mob_volant.y = 960-350-hauteur_mob_volant2; // ATTENTION : ici il faut mettre la hauteur mob volant qui correspond au numéro du bon mob

                dst_mob_volant_collision.x = dst_mob_volant.x;
                dst_mob_volant_collision.y = dst_mob_volant.y-40; // on améliore la hit box du mob volant
                
                if (hauteur_mob_volant2 < 300 && vers_le_haut2 == 1){
                    hauteur_mob_volant2 += 10;
                }
                else if (hauteur_mob_volant2 >= 0 && vers_le_haut2 == 0){
                    hauteur_mob_volant2 -= 10;
                }
                else if (vers_le_haut2 == 1){
                    vers_le_haut2 = 0;
                }
                else{
                    vers_le_haut2 = 1;
                }
                SDL_RenderCopy(renderer, texture_mob_volant, &src_mob_volant, &dst_mob_volant);  
                
                //collision avec le mob volant 2 et attaque
                if (collision(&dst_perso, &dst_mob_volant_collision) != 0 && !attaque_status){ //attention il n'y a pas de collision lorsque la fonction collision renvoie 0
                    mort = 1;
                }
                else if (attaque_status == 1 && collision(&dst_perso, &dst_mob_volant_collision) != 0){
                    mob_volant2=0;
                }
            }//fin mob volant 2

                //3ème mob volant
            if (mob_volant3 == 1){ //on regarde si le mob volant numéro 2 est en vie
                dst_mob_volant.x = 4670 - compteur_position_perso;
                dst_mob_volant.y = 240-hauteur_mob_volant3; // ATTENTION : ici il faut mettre la hauteur mob volant qui correspond au numéro du bon mob

                dst_mob_volant_collision.x = dst_mob_volant.x;
                dst_mob_volant_collision.y = dst_mob_volant.y-40; // on améliore la hit box du mob volant
                
                if (hauteur_mob_volant3 < 300 && vers_le_haut3 == 1){
                    hauteur_mob_volant3 += 10;
                }
                else if (hauteur_mob_volant3 >= 0 && vers_le_haut3 == 0){
                    hauteur_mob_volant3 -= 10;
                }
                else if (vers_le_haut3 == 1){
                    vers_le_haut3 = 0;
                }
                else{
                    vers_le_haut3 = 1;
                }
                SDL_RenderCopy(renderer, texture_mob_volant, &src_mob_volant, &dst_mob_volant);  
                
                //collision avec le mob volant 3 et attaque
                if (collision(&dst_perso, &dst_mob_volant_collision) != 0 && !attaque_status){ //attention il n'y a pas de collision lorsque la fonction collision renvoie 0
                    mort = 1;
                }
                else if (attaque_status == 1 && collision(&dst_perso, &dst_mob_volant_collision) != 0){
                    mob_volant3=0;
                }
            }//fin mob volant 3

            //fin mobs volants

 
            collision_sol = false;
            for (int x = dst_perso.x+xpos_map+85; x < dst_perso.x + dst_perso.w+xpos_map-85; x++) { //parcours les pixels_plage de la hitbox du perso en x
                int y = dst_perso.y + dst_perso.h-46;  // y coordinate of the top side
                Uint32 pixel = pixels_plage[y * nb_map_surface_plage->w + x]; //recupere la couleur du pixel 
                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_plage->format, &r, &g, &b);  //recupere les valeurs r,g,b du pixel
                
                if (r==1 && g==1 && b==1){//si le pixel est noir
                    collision_sol = true;
                }            
            }
            collision_plafond = false; //pour les bloc il faut en faire une aitre qui colle plus a la hitbox du perso que pour les pics ou les mobs
            for (int x = dst_perso.x+xpos_map+80; x < dst_perso.x + dst_perso.w+xpos_map-80; x++) { //parcours les pixels_plage de la hitbox du perso en x
                int y = dst_perso.y;  // y coordinate of the top side
                Uint32 pixel = pixels_plage[y * nb_map_surface_plage->w + x]; //recupere la couleur du pixel
                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_plage->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r==1 && g==1 && b==1){
                    collision_plafond = true;
                }            
                }


            



        //gère la chute du perso
            if (collision_sol == false && !jump_status){
                en_chute = 1;
            }

            if (en_chute && dst_perso.y <= 710){ // CHUTE PERSO : ATTENTION il faut que ce soit strictement inférieur à 710 car on fait descendre le perso ensuite de 50 pixel au max et le perso mesure 200 pixels_plage de hauteur et la fenêtre fait 960 pixels_plage en y, donc sinon le perso sortirait de la map
                if (attaque_status == 1){ //le perso ne peut pas attaquer pendant le saut
                    attaque_status = 0;
                }
                dst_perso.y += 50;
                for (int x = dst_perso.x+xpos_map+95; x < dst_perso.x + dst_perso.w+xpos_map-95; x++) { //parcours les pixels_plage de la hitbox du perso en x
                    int y = dst_perso.y + dst_perso.h-46;  // y coordinate of the top side
                    Uint32 pixel = pixels_plage[y * nb_map_surface_plage->w + x]; //recupere la couleur du pixel
                    Uint8 r, g, b;
                    SDL_GetRGB(pixel, nb_map_surface_plage->format, &r, &g, &b);  //recupere les valeurs r,g,b du pixel
                    if (r==1 && g==1 && b==1){
                        collision_sol = true;
                    }   
                }
                if (collision_sol == true){ // on regarde si le perso est dans le sol
                    while(collision_sol == true){ // dans ce cas on remonte le perso jusqu'à ce qu'il ne touche plus le sol
                        collision_sol = false;
                        dst_perso.y -= 1;
                        for (int x = dst_perso.x+xpos_map+95; x < dst_perso.x + dst_perso.w+xpos_map-95; x++) { //parcours les pixels_plage de la hitbox du perso en x
                            int y = dst_perso.y + dst_perso.h-46;  // y coordinate of the top side
                            Uint32 pixel = pixels_plage[y * nb_map_surface_plage->w + x]; //recupere la couleur du pixel
                            Uint8 r, g, b;
                            SDL_GetRGB(pixel, nb_map_surface_plage->format, &r, &g, &b);  //recupere les valeurs r,g,b du pixel
                            if (r==1 && g==1 && b==1){
                                collision_sol = true;
                            }            
                        }
                    }
                    dst_perso.y += 1;
                    en_chute = 0;
                    jump_avant_arriere = 0;
                }

                if (collision_mur_droit == true && mouvement_arriere == 0){ // Pour éviter les bugs de collisions et que le perso traverse le coin de la plateforme
                    xpos_map -= 20;
                    compteur_position_perso -= 20;
                }

                if (collision_mur_gauche == true && mouvement_avant == 0){ // Pour éviter les bugs de collisions et que le perso traverse le coin de la plateforme
                    xpos_map += 20;
                    compteur_position_perso += 20;
                }


                if (mouvement_arriere == 0){
                    x = 0;
                    y = 400;
                    SDL_Rect src_perso = {x, y, 100, 100};
                    SDL_RenderCopy(renderer,perso_texture,&src_perso,&dst_perso);
                }
                else{
                    x = 400;
                    y = 400;
                    SDL_Rect src_perso = {x, y, 100, 100};
                    SDL_RenderCopy(renderer,perso_texture,&src_perso,&dst_perso);
                
                }
            }
            //fin de la chute du perso



            if (jump_status == 1 && affiche == 3 && mort == 0){ //GÈRE LE SAUT, on met mort == 0 pour éviter un bug d'affichage qui affiche encore le saut du perso pendant une demie seconde dans le menu du jeu
                if (attaque_status == 1){ //le perso ne peut pas attaquer pendant le saut
                    attaque_status = 0;
                }

                if (jump_avant_arriere == 1){
                    x = List_x_jump_avant[j];
                    y = List_y_jump_avant[j];
                }
                else if (jump_avant_arriere == 2){
                    x = List_x_jump_arriere[j];
                    y = List_y_jump_arriere[j];
                }


                SDL_Rect src_perso = {x, y, 100, 100};

                if (dst_perso.y >= 50){    
                    if (j==1){
                        if (collision_plafond){ //si le perso touche le plafond
                            j=4;
                            jump_status = 0;
                        }
                        else{
                        dst_perso.y -= 50;
                        }  
                    }
                    else if (j==2){
                        if (collision_plafond){
                            j=4;
                            jump_status = 0;
                        }
                        else{
                        dst_perso.y -= 50;
                        }

                    }
                    else if (j==3){
                        if (collision_plafond){
                            j=4;
                            jump_status = 0;
                        }
                        else{
                        dst_perso.y -= 50;
                        }

                    }
                }
                else{
                    j = 4;
                }
                
                //Remarque : pour le saut : Un bloc = 50 pixels_plage. Attention, x et y correspondent au point en haut à gauche de l'image
                    
                if (state[SDL_SCANCODE_RIGHT] && !collision_mur_droit) { //la touche droite est appuyée pendant le saut
                    xpos_map += 5; // ATTENTION, la map est déjà déplacé avec le if (state[SDL_SCANCODE_RIGHT]) plus bas, donc il ne faut pas trop l'avancer encore ici
                    jump_avant_arriere = 1;
                    compteur_position_perso += 5;
                }
                else if (state[SDL_SCANCODE_LEFT] && !collision_mur_gauche) { //la touche gauche est appuyée pendant le saut
                    xpos_map -= 5; // même remarque que pour la touche droite
                    jump_avant_arriere = 2;
                    compteur_position_perso -= 5;
                }

                SDL_RenderCopy(renderer,perso_texture,&src_perso,&dst_perso);

                j++;
                
                if (j == 4 || j == 5){ // il faut mettre j = 5 aussi car si il y a une collision avec le plafond, on met j = 4, sauf qu'ensuite on incrémente encore de 1, donc il faut qu'on ait le cas j=5 qui est quand il y a une collison avec le plafond
                    jump_status = 0;
                    j = 0;
                    en_chute = 1;
                }



            } 
            // fin du saut


            //deplacement perso quand il ne saute pas, n'attaque pas et ne chute pas
                //ATTENTION : L'ordre est important, ce bloc doit être après le bloc de saut et de la chute, sinon un moment on affiche plusieurs sprite en même temps
            if (!jump_status && !attaque_status && !en_chute){ //si on est en jeu et que le perso ne saute pas et n'attaque pas

                SDL_Rect src_perso = {x, y, 100, 100}; 
                SDL_RenderCopy(renderer,perso_texture,&src_perso,&dst_perso); //affiche le perso quand il court            
            }
            //fin deplacement perso
        



            if (attaque_status == 1 && jump_status == 0 && en_chute == 0){ //gère l'attaque
                if (attaque_avant_arriere == 1){
                    x = List_x_attaque_avant[attaque];
                    y = List_y_attaque_avant[attaque];
                }
                else if (attaque_avant_arriere == 2){
                    x = List_x_attaque_arriere[attaque];
                    y = List_y_attaque_arriere[attaque];
                }
                SDL_Rect src_perso = {x, y, 100, 100};

                if (state[SDL_SCANCODE_RIGHT] && !collision_mur_droit) { //la touche droite est appuyée pendant l'attaque
                    attaque_avant_arriere = 1; //Attention, comme pour le saut, la map est déjà déplacée avec le if (state[SDL_SCANCODE_RIGHT]) plus bas, donc pas besoin de l'avancer ici
                }
                else if (state[SDL_SCANCODE_LEFT] && !collision_mur_gauche) { //la touche gauche est appuyée pendant l'attaque
                    attaque_avant_arriere = 2;
                }

                SDL_RenderCopy(renderer,perso_texture,&src_perso,&dst_perso); 

                attaque++;

                if (attaque == 6){
                    if (attaque_avant_arriere == 1){
                        x = 0;
                        y = 0;
                    }
                    else if (attaque_avant_arriere == 2){
                        x = 400;
                        y = 100;
                    }
                    attaque_status = 0;
                    attaque = 0;
                    attaque_avant_arriere = 0;
                }
            } //fin de l'attaque

            if (state[SDL_SCANCODE_RIGHT]) { //déplacement du perso vers la droite
                if (collision_mur_droit == false ){
                    xpos_map += 20;
                    compteur_position_perso += 20;
                }
                if (mouvement_avant == 0){
                    mouvement_avant = 3;
                }
                else if (mouvement_avant % 9 == 0){ // pour sauter la sprite de l'arret quand le perso est en pleine course
                    mouvement_avant = mouvement_avant + 1;
                }
                mouvement_avant = mouvement_avant + 1;
                mouvement_arriere = 0;
                x = deplacement_en_x_avant(mouvement_avant);
                y = deplacement_en_y_avant(mouvement_avant);
            }

            if (!state[SDL_SCANCODE_RIGHT] && mouvement_arriere == 0){ //le personnage arrête de marcher ou courir vers la droite
                mouvement_avant = 3;
                x = 0;
                y = 0;
            }


            if (state[SDL_SCANCODE_LEFT]) { //déplacement du perso vers la gauche
                if (collision_mur_gauche == false ){
                    xpos_map -= 20;
                    compteur_position_perso -= 20;
                }
                if (mouvement_arriere == 0){
                    mouvement_arriere = 3;
                }
                else if (mouvement_arriere % 9 == 0){ // pour sauter la sprite de l'arret quand le perso est en pleine course
                    mouvement_arriere = mouvement_arriere + 1;
                }
                mouvement_arriere = mouvement_arriere + 1;
                mouvement_avant = 0;       
                x = deplacement_en_x_arriere(mouvement_arriere);
                y = deplacement_en_y_arriere(mouvement_arriere);
            }

            if (!state[SDL_SCANCODE_LEFT] && mouvement_avant == 0){ //le personnage arrête de marcher ou courir vers la gauche
                mouvement_arriere = 3;
                x = 400;
                y = 100;
            }


            if (state[SDL_SCANCODE_SPACE]){ // touche espace
                if (collision_sol == true ){ // si le perso est sur le sol, pour éviter de sauter quand on est déjà en l'air
                    jump_status = 1;
                    if (mouvement_arriere == 0){ // saut avant
                        jump_avant_arriere = 1;
                    }
                    else { // saut arrière
                        jump_avant_arriere = 2;
                    }
                }
            }

        

            if(dst_perso.y > 710){ // Perso tombe dans le vide, car sa hauteur est trop basse. ATTENTION : ça doit obligatoirement être placé après le bloc if qui gère la chute
                mort = 1;
            }  

            if (xpos_map >= 10330){
            affiche = 0;
            mort = 1;
            nb_mort = nb_mort - 1;
            SDL_RenderCopy(renderer,tex_win_screen,NULL,NULL);
            SDL_RenderPresent(renderer);
            SDL_Delay(700);
            } 


            if (mort ==1){
                affiche=0;
                dst_perso.x = 615;
                dst_perso.y = 600; //ça va permettre aussi de mettre collision_sol à true
                mort = 0;
                compteur_position_perso = 0; //on remet à 0 le compteur de la position du perso, pour réinitialiser les mobs
                nb_mort+=1;
                mob_sol = 1;
                mob_volant = 1;
                mob_volant2 = 1;
                mob_volant3 = 1;
                //hauteur_mob_volant = 0;
                //hauteur_mob_volant2 = 250;
                compteur_piece = 0;
                piece1 = 1;
                piece2 = 1;
                piece3 = 1;
                if (xpos_map<10300){
                SDL_RenderCopy(renderer,tex_game_over,NULL,NULL);
                SDL_RenderPresent(renderer);
                SDL_Delay(700);
                }
                xpos_map = 200;

            }



        } //fin de la boucle if affiche == 3





        if (affiche == 3 && fond == 1){


            collision_mur_gauche = false;
            for (int y = dst_perso.y+10; y < dst_perso.y + dst_perso.h-46; y++) { //parcours les pixels_bar de la hitbox du perso en y
                int x = dst_perso.x +xpos_map+50;  // coordonnée x du coté gauche de la hitbox
                Uint32 pixel = pixels_bar[y * nb_map_surface_bar->w + x]; //recupere la couleur du pixel

                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_bar->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r==1 && g==1 && b==1){
                    collision_mur_gauche = true;
                }    
            }
            collision_mur_droit = false;
            for (int y = dst_perso.y+10; y < dst_perso.y + dst_perso.h-46; y++) { //parcours les pixels_bar de la hitbox du perso en y
                int x = dst_perso.x + dst_perso.w +xpos_map-50;  // coordonnée x du coté droit de la hitbox
                Uint32 pixel = pixels_bar[y * nb_map_surface_bar->w + x]; //recupere la couleur du pixel

                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_bar->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r==1 && g==1 && b==1){
                    collision_mur_droit = true; 
                }
            }
            
            collision_sol = false;
            for (int x = dst_perso.x+xpos_map+95; x < dst_perso.x + dst_perso.w+xpos_map-95; x++) { //parcours les pixels_bar de la hitbox du perso en x
                int y = dst_perso.y + dst_perso.h-46;  // y coordinate of the top side
                Uint32 pixel = pixels_bar[y * nb_map_surface_bar->w + x]; //recupere la couleur du pixel
                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_bar->format, &r, &g, &b);  //recupere les valeurs r,g,b du pixel
                if (r==1 && g==1 && b==1){
                    collision_sol = true;
                }            
            }

            //meurt si il y a des pics a droite
            for (int y = dst_perso.y; y < dst_perso.y + dst_perso.h-47; y++) { //parcours les pixels_bar de la hitbox du perso en y
                int x = dst_perso.x +xpos_map+50;  // coordonnée x du coté gauche de la hitbox
                Uint32 pixel = pixels_bar[y * nb_map_surface_bar->w + x]; //recupere la couleur du pixel

                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_bar->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r == 100 && g == 193 && b ==73 && perso == 1) { // Vérifie si le pixel est bleu
                    mort = 1;
                }
                else if (r == 198 && g == 80 && b == 68 && perso == 3){
                    mort = 1;
                }
                else if (r == 193 && g == 171 && b == 73 && perso == 4){
                    mort = 1;
                }
                else if (r == 62 && g == 62 && b == 204 && perso == 2){
                    mort = 1;
                }       
            }
            //meurt si il y a des pics a gauche
            for (int y = dst_perso.y; y < dst_perso.y + dst_perso.h-46; y++) { //parcours les pixels_bar de la hitbox du perso en y
                int x = dst_perso.x + dst_perso.w +xpos_map-50;  // x coordinate of the left side
                Uint32 pixel = pixels_bar[y * nb_map_surface_bar->w + x]; //recupere la couleur du pixel

                Uint8 r, g, b; //récupère les valeurs r,g,b du pixel
                SDL_GetRGB(pixel, nb_map_surface_bar->format, &r, &g, &b); //récupère les valeurs r,g,b du pixel
                if (r == 100 && g == 193 && b ==73 && perso == 1) { // Vérifie si le pixel est bleu
                    mort = 1;
                }
                else if (r == 198 && g == 80 && b == 68 && perso == 3){
                    mort = 1;
                }
                else if (r == 193 && g == 171 && b == 73 && perso == 4){
                    mort = 1;
                }
                else if (r == 62 && g == 62 && b == 204 && perso == 2){
                    mort = 1;
                }    
            }
            //meurt si il y a des pics en bas
            for (int x = dst_perso.x+xpos_map+95; x < dst_perso.x + dst_perso.w+xpos_map-95; x++) { //parcours les pixels_bar de la hitbox du perso en x
                int y = dst_perso.y + dst_perso.h-40;  // y coordinate of the top side
                Uint32 pixel = pixels_bar[y * nb_map_surface_bar->w + x]; //recupere la couleur du pixel
                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_bar->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r == 100 && g == 193 && b ==73 && perso == 1) { // Vérifie si le pixel est bleu
                    mort = 1;
                }
                else if (r == 198 && g == 80 && b == 68 && perso == 3){ // Vérifie si le pixel est 
                    mort = 1;
                }
                else if (r == 193 && g == 171 && b == 73 && perso == 4){ // Vérifie si le pixel est
                    mort = 1;
                }
                else if (r == 62 && g == 62 && b == 204&& perso == 2){ // Vérifie si le pixel est 
                    mort = 1;
                }            
            }
            for (int x = dst_perso.x+xpos_map+95; x < dst_perso.x + dst_perso.w+xpos_map-95; x++) { //parcours les pixels_bar de la hitbox du perso en x
                int y = dst_perso.y ;  // y coordinate of the top side
                Uint32 pixel = pixels_bar[y * nb_map_surface_bar->w + x]; //recupere la couleur du pixel
                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_bar->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r == 100 && g == 193 && b ==73 && perso == 1) { // Vérifie si le pixel est bleu
                    mort = 1;
                }
                else if (r == 198 && g == 80 && b ==68 && perso == 3){ // Vérifie si le pixel est 
                    mort = 1;
                }
                else if (r == 193 && g == 171 && b == 73 && perso == 4){ // Vérifie si le pixel est
                    mort = 1;
                }
                else if (r == 62 && g == 62 && b == 204&& perso == 2){ // Vérifie si le pixel est 
                    mort = 1;
                }            
            }

            //pieces
            src_piece.x = compteur_piece_x(compteur_piece);
            src_piece.y = compteur_piece_y(compteur_piece);
            SDL_RenderCopy(renderer, texture_piece_cpt, &src_piece, &dst_piece); // affiche le COMPTEUR de pièces en haut à gauche


            if (piece1 == 1){ //la pièce 1 n'a pas été récupéré
                dst_piece_map.x = 2500 - compteur_position_perso; //on fait bouger la pièce avec la map
                dst_piece_map.y = 704;
                if (collision(&dst_perso, &dst_piece_map) != 0){ //si le perso touche la pièce
                    piece1 = 0; //la pièce disparait
                    compteur_piece ++; //on incrémente le compteur de pièces
                }
                else{
                    SDL_RenderCopy(renderer, texture_piece_map, NULL, &dst_piece_map);
                }
            }


            if (piece2 == 1){ //la pièce 1 n'a pas été récupéré
                dst_piece_map.x = 2000 - compteur_position_perso; //on fait bouger la pièce avec la map
                dst_piece_map.y = 404;
                if (collision(&dst_perso, &dst_piece_map) != 0){ //si le perso touche la pièce
                    piece2 = 0; //la pièce disparait
                    compteur_piece ++; //on incrémente le compteur de pièces
                }
                else{
                    SDL_RenderCopy(renderer, texture_piece_map, NULL, &dst_piece_map);
                }
            }


            if (piece3 == 1){ //la pièce 1 n'a pas été récupéré
                dst_piece_map.x = 9500 - compteur_position_perso; //on fait bouger la pièce avec la map
                dst_piece_map.y = 404;
                if (collision(&dst_perso, &dst_piece_map) != 0){ //si le perso touche la pièce
                    piece3 = 0; //la pièce disparait
                    compteur_piece ++; //on incrémente le compteur de pièces
                }
                else{
                    SDL_RenderCopy(renderer, texture_piece_map, NULL, &dst_piece_map);
                }
            }

            //fin pieces


            // mob sol
            if (mob_sol == 1){
                dst_mob_sol.y = 650;
                dst_mob_sol.x = 4000 - position_mob_sol - compteur_position_perso;

                dst_mob_sol_collision.x = dst_mob_sol.x + 115;
                dst_mob_sol_collision.y = dst_mob_sol.y + 40; // COLLISION : on améliore la hit box du mob sol, SERT UNIQUEMENT POUR LA COLLISION

                if (position_mob_sol <= 200 && vers_gauche == 1){
                    position_mob_sol += 10;
                    x_mob_sol = deplacement_x_mob_sol_arriere(mouvement_sol_arriere);
                    y_mob_sol = deplacement_y_mob_sol_arriere(mouvement_sol_arriere);
                    src_mob_sol.x = x_mob_sol;
                    src_mob_sol.y = y_mob_sol;
                    mouvement_sol_arriere ++;
                    mouvement_sol_avant = 0;
                }
                else if (position_mob_sol >= 0 && vers_gauche == 0){
                    position_mob_sol -= 10;
                    x_mob_sol = deplacement_x_mob_sol_avant(mouvement_sol_avant);
                    y_mob_sol = deplacement_y_mob_sol_avant(mouvement_sol_avant);
                    src_mob_sol.x = x_mob_sol;
                    src_mob_sol.y = y_mob_sol;
                    mouvement_sol_avant ++;
                    mouvement_sol_arriere = 0;
                }
                else if (vers_gauche == 1){
                    vers_gauche = 0;
                }
                else{
                    vers_gauche = 1;
                }
                
                
                SDL_RenderCopy(renderer, texture_mob_sol_bar, &src_mob_sol, &dst_mob_sol);
                

                //collsion avec le mob sol et attaque
                if (collision(&dst_perso, &dst_mob_sol_collision) != 0 && !attaque_status){
                    mort = 1;
                } 
                else if (attaque_status == 1 && collision(&dst_perso, &dst_mob_sol_collision) != 0){
                    mob_sol=0;
                }
            } 
            //fin mob sol


            //mobs volants
            //ces 5 lignes doivent être EN DEHORS DES IF mob_volant == 1, car commun pour tous les mobs volants
            x_mob_volant = deplacement_x_mob_volant(compteur_volant);
            y_mob_volant = deplacement_y_mob_volant(compteur_volant);
            src_mob_volant.x = x_mob_volant;
            src_mob_volant.y = y_mob_volant;
            compteur_volant++;

            //1er mob volant
            if (mob_volant == 1){ //on regarde si le mob volant numéro 1 est en vie
                dst_mob_volant.x = 1100 - compteur_position_perso; // Pour que le mob volant reste sur LA MÊME ligne verticale quand le perso bouge
                dst_mob_volant.y = 960-350-hauteur_mob_volant;

                dst_mob_volant_collision.x = dst_mob_volant.x;
                dst_mob_volant_collision.y = dst_mob_volant.y-40; // COLLISION : on améliore la hit box du mob volant, SERT UNIQUEMENT POUR LA COLLISION
                
                if (hauteur_mob_volant < 300 && vers_le_haut == 1){
                    hauteur_mob_volant += 10;
                }
                else if (hauteur_mob_volant >= 0 && vers_le_haut == 0){
                    hauteur_mob_volant -= 10;
                }
                else if (vers_le_haut == 1){
                    vers_le_haut = 0;
                }
                else{
                    vers_le_haut = 1;
                }
                SDL_RenderCopy(renderer, texture_mob_volant_bar, &src_mob_volant, &dst_mob_volant);
            
                //collision avec le mob volant et attaque
                if (collision(&dst_perso, &dst_mob_volant_collision) != 0 && !attaque_status){ //attention il n'y a pas de collision lorsque la fonction collision renvoie 0
                    mort = 1;
                } 
                else if (attaque_status == 1 && collision(&dst_perso, &dst_mob_volant_collision) != 0){
                    mob_volant=0;
                }
                    //fin mob volant 1
            }

                //2ème mob volant
            if (mob_volant2 == 1){ //on regarde si le mob volant numéro 2 est en vie
                dst_mob_volant.x = 7000 - compteur_position_perso;
                dst_mob_volant.y = 960-350-hauteur_mob_volant2; // ATTENTION : ici il faut mettre la hauteur mob volant qui correspond au numéro du bon mob

                dst_mob_volant_collision.x = dst_mob_volant.x;
                dst_mob_volant_collision.y = dst_mob_volant.y-40; // on améliore la hit box du mob volant
                
                if (hauteur_mob_volant2 < 300 && vers_le_haut2 == 1){
                    hauteur_mob_volant2 += 10;
                }
                else if (hauteur_mob_volant2 >= 0 && vers_le_haut2 == 0){
                    hauteur_mob_volant2 -= 10;
                }
                else if (vers_le_haut2 == 1){
                    vers_le_haut2 = 0;
                }
                else{
                    vers_le_haut2 = 1;
                }
                SDL_RenderCopy(renderer, texture_mob_volant_bar, &src_mob_volant, &dst_mob_volant);  
                
                //collision avec le mob volant 2 et attaque
                if (collision(&dst_perso, &dst_mob_volant_collision) != 0 && !attaque_status){ //attention il n'y a pas de collision lorsque la fonction collision renvoie 0
                    mort = 1;
                }
                else if (attaque_status == 1 && collision(&dst_perso, &dst_mob_volant_collision) != 0){
                    mob_volant2=0;
                }
            }//fin mob volant 2

                //3ème mob volant
            if (mob_volant3 == 1){ //on regarde si le mob volant numéro 2 est en vie
                dst_mob_volant.x = 5100 - compteur_position_perso;
                dst_mob_volant.y = 610-hauteur_mob_volant3; // ATTENTION : ici il faut mettre la hauteur mob volant qui correspond au numéro du bon mob

                dst_mob_volant_collision.x = dst_mob_volant.x;
                dst_mob_volant_collision.y = dst_mob_volant.y-40; // on améliore la hit box du mob volant
                
                if (hauteur_mob_volant3 < 300 && vers_le_haut3 == 1){
                    hauteur_mob_volant3 += 10;
                }
                else if (hauteur_mob_volant3 >= 0 && vers_le_haut3 == 0){
                    hauteur_mob_volant3 -= 10;
                }
                else if (vers_le_haut3 == 1){
                    vers_le_haut3 = 0;
                }
                else{
                    vers_le_haut3 = 1;
                }
                SDL_RenderCopy(renderer, texture_mob_volant_bar, &src_mob_volant, &dst_mob_volant);  
                
                //collision avec le mob volant 3 et attaque
                if (collision(&dst_perso, &dst_mob_volant_collision) != 0 && !attaque_status){ //attention il n'y a pas de collision lorsque la fonction collision renvoie 0
                    mort = 1;
                }
                else if (attaque_status == 1 && collision(&dst_perso, &dst_mob_volant_collision) != 0){
                    mob_volant3=0;
                }
            }//fin mob volant 3

            //fin mobs volants

 
            collision_sol = false;
            for (int x = dst_perso.x+xpos_map+85; x < dst_perso.x + dst_perso.w+xpos_map-85; x++) { //parcours les pixels_bar de la hitbox du perso en x
                int y = dst_perso.y + dst_perso.h-46;  // y coordinate of the top side
                Uint32 pixel = pixels_bar[y * nb_map_surface_bar->w + x]; //recupere la couleur du pixel 
                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_bar->format, &r, &g, &b);  //recupere les valeurs r,g,b du pixel
                
                if (r==1 && g==1 && b==1){//si le pixel est noir
                    collision_sol = true;
                }            
            }
            collision_plafond = false; //pour les bloc il faut en faire une aitre qui colle plus a la hitbox du perso que pour les pics ou les mobs
            for (int x = dst_perso.x+xpos_map+80; x < dst_perso.x + dst_perso.w+xpos_map-80; x++) { //parcours les pixels_bar de la hitbox du perso en x
                int y = dst_perso.y;  // y coordinate of the top side
                Uint32 pixel = pixels_bar[y * nb_map_surface_bar->w + x]; //recupere la couleur du pixel
                Uint8 r, g, b;
                SDL_GetRGB(pixel, nb_map_surface_bar->format, &r, &g, &b); //recupere les valeurs r,g,b du pixel
                if (r==1 && g==1 && b==1){
                    collision_plafond = true;
                }            
                }


            



        //gère la chute du perso
            if (collision_sol == false && !jump_status){
                en_chute = 1;
            }

            if (en_chute && dst_perso.y <= 710){ // CHUTE PERSO : ATTENTION il faut que ce soit strictement inférieur à 710 car on fait descendre le perso ensuite de 50 pixel au max et le perso mesure 200 pixels_bar de hauteur et la fenêtre fait 960 pixels_bar en y, donc sinon le perso sortirait de la map
                if (attaque_status == 1){ //le perso ne peut pas attaquer pendant le saut
                    attaque_status = 0;
                }
                dst_perso.y += 50;
                for (int x = dst_perso.x+xpos_map+95; x < dst_perso.x + dst_perso.w+xpos_map-95; x++) { //parcours les pixels_bar de la hitbox du perso en x
                    int y = dst_perso.y + dst_perso.h-46;  // y coordinate of the top side
                    Uint32 pixel = pixels_bar[y * nb_map_surface_bar->w + x]; //recupere la couleur du pixel
                    Uint8 r, g, b;
                    SDL_GetRGB(pixel, nb_map_surface_bar->format, &r, &g, &b);  //recupere les valeurs r,g,b du pixel
                    if (r==1 && g==1 && b==1){
                        collision_sol = true;
                    }   
                }
                if (collision_sol == true){ // on regarde si le perso est dans le sol
                    while(collision_sol == true){ // dans ce cas on remonte le perso jusqu'à ce qu'il ne touche plus le sol
                        collision_sol = false;
                        dst_perso.y -= 1;
                        for (int x = dst_perso.x+xpos_map+95; x < dst_perso.x + dst_perso.w+xpos_map-95; x++) { //parcours les pixels_bar de la hitbox du perso en x
                            int y = dst_perso.y + dst_perso.h-46;  // y coordinate of the top side
                            Uint32 pixel = pixels_bar[y * nb_map_surface_bar->w + x]; //recupere la couleur du pixel
                            Uint8 r, g, b;
                            SDL_GetRGB(pixel, nb_map_surface_bar->format, &r, &g, &b);  //recupere les valeurs r,g,b du pixel
                            if (r==1 && g==1 && b==1){
                                collision_sol = true;
                            }            
                        }
                    }
                    dst_perso.y += 1;
                    en_chute = 0;
                    jump_avant_arriere = 0;
                }

                if (collision_mur_droit == true && mouvement_arriere == 0){ // Pour éviter les bugs de collisions et que le perso traverse le coin de la plateforme
                    xpos_map -= 20;
                    compteur_position_perso -= 20;
                }

                if (collision_mur_gauche == true && mouvement_avant == 0){ // Pour éviter les bugs de collisions et que le perso traverse le coin de la plateforme
                    xpos_map += 20;
                    compteur_position_perso += 20;
                }


                if (mouvement_arriere == 0){
                    x = 0;
                    y = 400;
                    SDL_Rect src_perso = {x, y, 100, 100};
                    SDL_RenderCopy(renderer,perso_texture,&src_perso,&dst_perso);
                }
                else{
                    x = 400;
                    y = 400;
                    SDL_Rect src_perso = {x, y, 100, 100};
                    SDL_RenderCopy(renderer,perso_texture,&src_perso,&dst_perso);
                
                }
            }
            //fin de la chute du perso



            if (jump_status == 1 && affiche == 3 && mort == 0){ //GÈRE LE SAUT, on met mort == 0 pour éviter un bug d'affichage qui affiche encore le saut du perso pendant une demie seconde dans le menu du jeu
                if (attaque_status == 1){ //le perso ne peut pas attaquer pendant le saut
                    attaque_status = 0;
                }

                if (jump_avant_arriere == 1){
                    x = List_x_jump_avant[j];
                    y = List_y_jump_avant[j];
                }
                else if (jump_avant_arriere == 2){
                    x = List_x_jump_arriere[j];
                    y = List_y_jump_arriere[j];
                }


                SDL_Rect src_perso = {x, y, 100, 100};

                if (dst_perso.y >= 50){                    
                    if (j==1){
                        if (collision_plafond){ //si le perso touche le plafond
                            j=4;
                            jump_status = 0;
                        }
                        else{
                        dst_perso.y -= 50;
                        }  
                    }
                    else if (j==2){
                        if (collision_plafond){
                            j=4;
                            jump_status = 0;
                        }
                        else{
                        dst_perso.y -= 50;
                        }

                    }
                    else if (j==3){
                        if (collision_plafond){
                            j=4;
                            jump_status = 0;
                        }
                        else{
                        dst_perso.y -= 50;
                        }

                    }
                }            
                else{
                    j = 4;
                }

                //Remarque : pour le saut : Un bloc = 50 pixels_bar. Attention, x et y correspondent au point en haut à gauche de l'image
                    
                if (state[SDL_SCANCODE_RIGHT] && !collision_mur_droit) { //la touche droite est appuyée pendant le saut
                    xpos_map += 5; // ATTENTION, la map est déjà déplacé avec le if (state[SDL_SCANCODE_RIGHT]) plus bas, donc il ne faut pas trop l'avancer encore ici
                    jump_avant_arriere = 1;
                    compteur_position_perso += 5;
                }
                else if (state[SDL_SCANCODE_LEFT] && !collision_mur_gauche) { //la touche gauche est appuyée pendant le saut
                    xpos_map -= 5; // même remarque que pour la touche droite
                    jump_avant_arriere = 2;
                    compteur_position_perso -= 5;
                }

                SDL_RenderCopy(renderer,perso_texture,&src_perso,&dst_perso);

                j++;
                
                if (j == 4 || j == 5){ // il faut mettre j = 5 aussi car si il y a une collision avec le plafond, on met j = 4, sauf qu'ensuite on incrémente encore de 1, donc il faut qu'on ait le cas j=5 qui est quand il y a une collison avec le plafond
                    jump_status = 0;
                    j = 0;
                    en_chute = 1;
                }



            } 
            // fin du saut


            //deplacement perso quand il ne saute pas, n'attaque pas et ne chute pas
                //ATTENTION : L'ordre est important, ce bloc doit être après le bloc de saut et de la chute, sinon un moment on affiche plusieurs sprite en même temps
            if (!jump_status && !attaque_status && !en_chute){ //si on est en jeu et que le perso ne saute pas et n'attaque pas

                SDL_Rect src_perso = {x, y, 100, 100}; 
                SDL_RenderCopy(renderer,perso_texture,&src_perso,&dst_perso); //affiche le perso quand il court            
            }
            //fin deplacement perso
        



            if (attaque_status == 1 && jump_status == 0 && en_chute == 0){ //gère l'attaque
                if (attaque_avant_arriere == 1){
                    x = List_x_attaque_avant[attaque];
                    y = List_y_attaque_avant[attaque];
                }
                else if (attaque_avant_arriere == 2){
                    x = List_x_attaque_arriere[attaque];
                    y = List_y_attaque_arriere[attaque];
                }
                SDL_Rect src_perso = {x, y, 100, 100};

                if (state[SDL_SCANCODE_RIGHT] && !collision_mur_droit) { //la touche droite est appuyée pendant l'attaque
                    attaque_avant_arriere = 1; //Attention, comme pour le saut, la map est déjà déplacée avec le if (state[SDL_SCANCODE_RIGHT]) plus bas, donc pas besoin de l'avancer ici
                }
                else if (state[SDL_SCANCODE_LEFT] && !collision_mur_gauche) { //la touche gauche est appuyée pendant l'attaque
                    attaque_avant_arriere = 2;
                }

                SDL_RenderCopy(renderer,perso_texture,&src_perso,&dst_perso); 

                attaque++;

                if (attaque == 6){
                    if (attaque_avant_arriere == 1){
                        x = 0;
                        y = 0;
                    }
                    else if (attaque_avant_arriere == 2){
                        x = 400;
                        y = 100;
                    }
                    attaque_status = 0;
                    attaque = 0;
                    attaque_avant_arriere = 0;
                }
            } //fin de l'attaque

            if (state[SDL_SCANCODE_RIGHT]) { //déplacement du perso vers la droite
                if (collision_mur_droit == false ){
                    xpos_map += 20;
                    compteur_position_perso += 20;
                }
                if (mouvement_avant == 0){
                    mouvement_avant = 3;
                }
                else if (mouvement_avant % 9 == 0){ // pour sauter la sprite de l'arret quand le perso est en pleine course
                    mouvement_avant = mouvement_avant + 1;
                }
                mouvement_avant = mouvement_avant + 1;
                mouvement_arriere = 0;
                x = deplacement_en_x_avant(mouvement_avant);
                y = deplacement_en_y_avant(mouvement_avant);
            }

            if (!state[SDL_SCANCODE_RIGHT] && mouvement_arriere == 0){ //le personnage arrête de marcher ou courir vers la droite
                mouvement_avant = 3;
                x = 0;
                y = 0;
            }


            if (state[SDL_SCANCODE_LEFT]) { //déplacement du perso vers la gauche
                if (collision_mur_gauche == false ){
                    xpos_map -= 20;
                    compteur_position_perso -= 20;
                }
                if (mouvement_arriere == 0){
                    mouvement_arriere = 3;
                }
                else if (mouvement_arriere % 9 == 0){ // pour sauter la sprite de l'arret quand le perso est en pleine course
                    mouvement_arriere = mouvement_arriere + 1;
                }
                mouvement_arriere = mouvement_arriere + 1;
                mouvement_avant = 0;       
                x = deplacement_en_x_arriere(mouvement_arriere);
                y = deplacement_en_y_arriere(mouvement_arriere);
            }

            if (!state[SDL_SCANCODE_LEFT] && mouvement_avant == 0){ //le personnage arrête de marcher ou courir vers la gauche
                mouvement_arriere = 3;
                x = 400;
                y = 100;
            }


            if (state[SDL_SCANCODE_SPACE]){ // touche espace
                if (collision_sol == true ){ // si le perso est sur le sol, pour éviter de sauter quand on est déjà en l'air
                    jump_status = 1;
                    if (mouvement_arriere == 0){ // saut avant
                        jump_avant_arriere = 1;
                    }
                    else { // saut arrière
                        jump_avant_arriere = 2;
                    }
                }
            }

        

            if(dst_perso.y > 710){ // Perso tombe dans le vide, car sa hauteur est trop basse. ATTENTION : ça doit obligatoirement être placé après le bloc if qui gère la chute
                mort = 1;
                
            }  

            if (xpos_map >= 10330){
            affiche = 0;
            mort = 1;
            nb_mort = nb_mort - 1;
            SDL_RenderCopy(renderer,tex_win_screen,NULL,NULL);
            SDL_RenderPresent(renderer);
            SDL_Delay(700);
            } 


            if (mort ==1){
                affiche=0;
                dst_perso.x = 615;
                dst_perso.y = 600; //ça va permettre aussi de mettre collision_sol à true
                mort = 0;
                compteur_position_perso = 0; //on remet à 0 le compteur de la position du perso, pour réinitialiser les mobs
                nb_mort+=1;
                mob_sol = 1;
                mob_volant = 1;
                mob_volant2 = 1;
                mob_volant3 = 1;
                //hauteur_mob_volant = 0;
                //hauteur_mob_volant2 = 250;
                compteur_piece = 0;
                piece1 = 1;
                piece2 = 1;
                piece3 = 1;
                if (xpos_map<10300){
                SDL_RenderCopy(renderer,tex_game_over,NULL,NULL);
                SDL_RenderPresent(renderer);
                SDL_Delay(700);
                }
                xpos_map = 200;

            }



        } //fin de la boucle if affiche == 3 && fond == 1


        if (idfiche == 1){ //affiche la fiche identité
            SDL_RenderCopy(renderer, tex_idfiche, NULL, &dst_idfiche);
        }

        // Mettre à jour l'affichage
        SDL_RenderPresent(renderer); //affiche l'ecran
        SDL_Delay(80); 
        
    } //fin boucle while principale

    free(List_x_jump_avant);
    free(List_y_jump_avant);
    free(List_x_jump_arriere);
    free(List_y_jump_arriere);
    free(List_x_attaque_avant);
    free(List_y_attaque_avant);
    free(List_x_attaque_arriere);
    free(List_y_attaque_arriere);



Quit :
    if (nb_map_surface_plage != NULL) {
    SDL_FreeSurface(nb_map_surface_plage);
    }
    if (nb_map_surface_bar != NULL){
    SDL_FreeSurface(nb_map_surface_bar);
    }
    if (window != NULL){
        SDL_DestroyWindow(window);
    }
    if (renderer != NULL){
        SDL_DestroyRenderer(renderer);
    }
    if (texture != NULL){
        SDL_DestroyTexture(texture);
    }
    if (bgMusic != NULL) {
    Mix_FreeMusic(bgMusic);
    }
    bgMusic = NULL;
    Mix_CloseAudio();

    SDL_Quit();
    return status;



}