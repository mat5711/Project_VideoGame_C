            // Mob code de Manu

            if (reload_mob==1 || true){ // charge tous les mobs
            //Création du mob
            SDL_Surface* img_mob = IMG_Load("static/Personnages/base.png"); //charge l'image du mob
            SDL_Texture* texture_mob1 = SDL_CreateTextureFromSurface(renderer, img_mob); //crée une texture a partir de l'image du mob
            Mob mob1 = {0, 200, texture_mob1}; //sprit et position du mob
            SDL_FreeSurface(img_mob);
            SDL_Rect src_mob = {sprite_x, sprite_y, 100, 100};
            SDL_RenderCopy(renderer, mob1.texture, &src_mob, &mob1Rect);  
            reload_mob=0; //empeche de recharger les mobs
            }
            //gere le deplacement du mob
            Mob mob1 = {0, 200, texture_mob1}; //sprit et position du mob
            if (direction_mob1) {
                mob1Rect.x += speed_mob1;
                if (mob1Rect.x >= 1500) {// coordonnée ou le mob change de direction
                    direction_mob1 = false;
                    incrementation_mob1=0;
                }
                sprite_x = deplacement_en_x_avant(incrementation_mob1);
                sprite_y = deplacement_en_y_avant(incrementation_mob1);
                incrementation_mob1++;
                } 
            else {
                mob1Rect.x -= speed_mob1;
                if (mob1Rect.x <= 200) {// coordonnée ou le mob change de direction
                    direction_mob1 = true;
                    incrementation_mob1=0;
                }
                sprite_x = deplacement_en_x_arriere(incrementation_mob1);
                sprite_y = deplacement_en_y_arriere(incrementation_mob1);
                incrementation_mob1++;
            }
            

            int col = collision(&dst_perso, &mob1Rect);
            //printf("attaque_avant_arriere = %d col = %d\n", attaque_avant_arriere,col);


            if (col == 2 ){
                if (attaque_avant_arriere==1){
                    SDL_DestroyTexture(mob1.texture);    
                }
                /*else {
                    printf("mort\n");
                }*/
            }
            else if(col ==1){
                if (attaque_avant_arriere==2){
                    SDL_DestroyTexture(mob1.texture);    
                }
                /*else{
                    printf("mort\n");
                }*/
            }
            /*else if (col !=0){
                printf("mort\n");
            }*/

            //else if (!col){
            //    mort = 1;
            //}
            