#include <stdio.h>
#include <stdlib.h>
#include "textures.h"
#include "sdl2-light.h"



//La fonction handle_events gère les événements SDL et modifie le monde de jeu en conséquence. Les événements pris en compte sont la fermeture de la fenêtre, l'appui sur les touches fléchées gauche et droite, l'appui sur la touche Échap, et l'appui sur les touches fléchées haut et bas

void handle_events(SDL_Event *event,world_t *world){
    Uint8 *keystates;
    while( SDL_PollEvent( event ) ) {
        
        //Si l'utilisateur a cliqué sur le X de la fenêtre
        if( event->type == SDL_QUIT ) {  //vérification de type de chaque événement à l'aide de event->type
            //On indique la fin du jeu
            world->gameover = 1;
        }
       
         //si une touche est appuyée
         if(event->type == SDL_KEYDOWN){
             //si la touche appuyée est 'D'
             if(event->key.keysym.sym == SDLK_d){
                 printf("La touche D est appuyée\n");
             }
              switch (event->key.keysym.sym){
              	case SDLK_LEFT:
              	 	world->ship.x-=MOVING_STEP;    //la poisitin du vaisseau deminuer avec MOVING_STEP à gauche si on tape sur "left"
              	 	print_sprite(&(world->ship)); 
              	 	break;
              	case SDLK_RIGHT:                      //la poisitin du vaisseau augmente avec MOVING_STEP à droite si on tape sur "right"
              	 	world->ship.x +=MOVING_STEP;
              	 	print_sprite(&(world->ship));
              	 	break;
              	 case SDLK_ESCAPE:
              	 	world->gameover=1;     // le jeux se ferme quand on appuyer sur la touche échape
              	 	break;
              	 case SDLK_UP:
              	 	world->vy=world->vy+1;  //augenter la vitesse avec la touche "up"
              	 	break;
              	 case SDLK_DOWN:
              	 	world->vy=world->vy-1; //déminuer la vitesse avec la touche "down"
              	 	break;
 		default:            
              	 	break;
              	 	}
         }
    }
    
}


 

void clean_textures(resources *textures){
     clean_texture(textures->background);
     clean_texture(textures->ship);

     clean_texture(textures->l_darrive);
     clean_texture(textures->meteorite);
     clean_font(textures->font);

    
}
 

void init_textures(SDL_Renderer *renderer, resources *textures){
    	textures->background = load_image( "ressources/space-background.bmp",renderer);
    	textures->ship = load_image( "ressources/spaceship.bmp",renderer);
    	textures->l_darrive= load_image( "ressources/finish_line.bmp",renderer);
    	textures->meteorite= load_image( "ressources/meteorite.bmp",renderer);
	textures->font= load_font("ressources/arial.ttf",14);
    

}

void apply_background(SDL_Renderer *renderer, SDL_Texture *texture){
    	if(texture != NULL){
      		apply_texture(texture, renderer, 0, 0);
    }
}


void apply_sprite(SDL_Renderer *renderer, SDL_Texture *texture, sprite_t *sprite){
    if(texture != NULL){
      	apply_texture(texture, renderer, sprite->x, sprite->y);
    }

    
}

void apply_walls(SDL_Renderer *renderer, SDL_Texture *texture, sprite_t *sprite){  //construire un mur on utulison deux boucle 
	if(texture != NULL){
    		for (int j=0; j<sprite->h/METEORITE_SIZE; j++) {         // premier boucle pour construire la hauteur avec les méteorites
    			for (int i=0; i<sprite->w/METEORITE_SIZE; i++) { // 2 ème boucle pour construire la largeur avec les méteorites
      				apply_texture(texture, renderer, sprite->x+i*METEORITE_SIZE, sprite->y+j*METEORITE_SIZE);
      		}
   	 }
    }
}
	

void refresh_graphics(SDL_Renderer *renderer, world_t *world,resources *textures){
    
    //on vide le renderer
    clear_renderer(renderer);
    
    //application des textures dans le renderer
    apply_background(renderer, textures->background);
    
    if(world->ship.visible==0){                    // si la valeur de visible égale nulle (par défaut ) donc on affiche le vaisseau
       apply_sprite(renderer,textures->ship,&(world->ship));
       }
       
    apply_sprite(renderer,textures->l_darrive,&(world->l_darrive));
   
    for(int i=0;i<NB_MUR ;i++){                    // boucle pour afficher les murs 
    	apply_walls(renderer,textures->meteorite,&(world->t_mur[i]));
	}
	
	
    char time_str[40];             //tableau pour stocker des caractères 
    sprintf(time_str, "Time : %d", SDL_GetTicks() / 1000);
    apply_text(renderer, 0, 10, 150, 50, time_str, textures->font); //afficher "time" et compter le temps 
    
    if(sprites_collide(&world->ship,&world->l_darrive,world)==1){       // le cas de la collision avec la ligne
	      sprintf(time_str, "You finished in %d s", SDL_GetTicks() / 1000); // on affiche le temps et la chaine de caractère " you finished"
	      apply_text(renderer, 50, 240, 200, 50, time_str, textures->font);
	      }
	for(int i=0;i<NB_MUR;i++){ //parcourir tous les murs 	      
	   if(sprites_collide(&world->ship,&world->t_mur[i],world)==1){ // le cas ou on a une colision avec un murs 
		      sprintf(time_str,"You lost!");   // on affiche la chaine de caractère " you lost!"
		      apply_text(renderer, 60, 200, 150, 50, time_str, textures->font);
	      }
	      }

	     
	    // on met à jour l'écran
    update_screen(renderer);
}




void clean(SDL_Window *window, SDL_Renderer * renderer, resources *textures, world_t * world){
    clean_data(world);
    clean_textures(textures);
    clean_sdl(renderer,window);
}


void init(SDL_Window **window, SDL_Renderer ** renderer, resources *textures, world_t * world){
    init_ttf();
    init_sdl(window,renderer,SCREEN_WIDTH, SCREEN_HEIGHT);
    init_data(world);
    init_textures(*renderer,textures);
   
}


	

