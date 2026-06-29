#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "monde.h"
#include "sdl2-light.h"




void init_sprite(sprite_t *sprite, int x, int y, int w, int h){
   sprite->x=x;
   sprite->y=y;
   sprite->w=w;
   sprite->h=h;
   sprite->visible=0;
   
}


void print_sprite(sprite_t *sprite){
	printf("Le sprite est a:(%d %d) sa largeur:%d sa hauteur:%d\n",sprite->x,sprite->y,sprite->w,sprite->h); // afficher les informations de 																sprite 
}

void init_data(world_t * world){
    
    //on n'est pas à la fin du jeu,
    world->gameover = 0;
    
    init_sprite(&world->ship,(SCREEN_WIDTH-SHIP_SIZE)/2,(SCREEN_HEIGHT-2*SHIP_SIZE),SHIP_SIZE,SHIP_SIZE);// positionner le vaisseau( ship)

    init_sprite(&world->l_darrive,0, -960,SCREEN_WIDTH,FINISH_LINE_HEIGHT); //positionner la ligne darriver

    world->vy=INITIAL_SPEED;  
    
    init_walls(world);

}

void init_walls(world_t * world){             // positionner l'ensemble des murs pour avoir les meme position  avec la vidéo démo


	 init_sprite(&world->t_mur[0],0,0,96,192);
	 init_sprite(&world->t_mur[1],SCREEN_WIDTH-3*METEORITE_SIZE,0,96,192);
	 init_sprite(&world->t_mur[2],0,-352,32,160);
	 init_sprite(&world->t_mur[3],SCREEN_WIDTH-3*METEORITE_SIZE,-352,224,160);
	 init_sprite(&world->t_mur[4],0,-672,96,192);
	 init_sprite(&world->t_mur[5],SCREEN_WIDTH-3*METEORITE_SIZE,-672,96,192);
	 init_sprite(&world->t_mur[6],SCREEN_WIDTH-6*METEORITE_SIZE,-352,224,160);


}


void clean_data(world_t *world){
             
}
int is_game_over(world_t *world){
    return world->gameover;
}

void update_data(world_t *world){

    world->l_darrive.y=world->l_darrive.y+world->vy;   //mettre à jour la position de la ligne d'arriver pour avoir une vitesse vy
    
    limite_gauche(&world->ship);
    limite_droite(&world->ship);

    
    for (int i=0;i<NB_MUR;i++){
  	handle_sprites_collision(&world->ship,&world->t_mur[i],world,1); //gérer la colision juste  avec tous les murs on inisialison 											make_disappear avec 1 
   }
   
   handle_sprites_collision(&world->ship,&world->l_darrive,world,0); //gérer la colision juste  avec tous les murs on inisialison make_disappear 										avec 0
   update_walls(world);



 }

void update_walls(world_t *world){
	for (int i=0;i<NB_MUR;i++){    //boucle pour parcourire tous les murs 
		world->t_mur[i].y=world->t_mur[i].y+world->vy;   // mettre à jour la position des mus pour avoir une vitesse vy
		}
}







void limite_gauche(sprite_t *sprite)

{
    if (sprite->x < 0)                 //si la position de centre du vaisseau sur laxe ox négatif
    {
        sprite->x = 0;                 // répositinner le sprite dans la position 0 de ox
    }
}

void limite_droite(sprite_t *sprite){
	if(sprite->x+sprite->w>SCREEN_WIDTH){         //vérification si le sprite dépasse la largeur de l'écran
		sprite->x=SCREEN_WIDTH-sprite->w;     //si oui la position de centre de sprite sur ox devient la largeur de l'écran moins la 								largeur du vaisseau
	}
}
	



int sprites_collide(sprite_t *sp1, sprite_t *sp2,world_t *world){
	
	if ((abs(sp1->x+sp1->w/2 -(sp2->x+sp2->w/2)) <=(sp1->w + sp2->w)/2) && (abs((sp1->y+sp1->h/2)-(sp2->y+sp2->h/2))<= (sp1->h +sp2->h)/2)){
		
        	return 1; // collision detected
    	}
    	else {
        	return 0; // no collision

    	}
}

	

void handle_sprites_collision(sprite_t *sp1, sprite_t *sp2,world_t *world, int make_disappear){
	if (sprites_collide(sp1,sp2,world)==1){  
		world->vy=0;                    //la vitesse vitical devient nulle
	  	if (make_disappear!=0) {       //la variable make_disappear à une valeur non nulle donc le sp1 dois etre invisible
	  	
	  		sp1->visible=1;        //le champ visible sert a controler la visibilité de sp1
	  		printf("You lost\n");

	  		world->gameover=1;     //le jeux s'arréte lors d'une collison
            	    }
            	 else{
            
            	 	printf("You win\n");
    			world->gameover=1;
    			}
            	   
	}
}



          
