#include "monde.h"

void test_init_sprite_param(sprite_t * sprite, int x, int y, int w, int h){
	init_sprite(sprite,x,y,w,h);
	print_sprite(sprite);
	}
	
void test_init_sprite(){
	sprite_t *sprite=malloc(sizeof(sprite_t));
	test_init_sprite_param(sprite,1,2,5,8);
	test_init_sprite_param(sprite,12,20,5,28);
	test_init_sprite_param(sprite,9,5,7,21);
	test_init_sprite_param(sprite,3,0,15,5);
	}


void test_limite_gauche_param(sprite_t * sprite, int x, int y, int w, int h){
	init_sprite(sprite,x,y,w,h);
	limite_gauche(sprite);
	}
	
void test_limite_gauche(){
	sprite_t *sprite=malloc(sizeof(sprite_t));
	test_limite_gauche_param(sprite,-100,10,9,7);
	print_sprite(sprite);
	}
	
void test_limite_droite_param(sprite_t * sprite, int x, int y, int w, int h){
	init_sprite(sprite,x,y,w,h);
	limite_droite(sprite);
	}
	
void test_limite_droite(){
	sprite_t *sprite=malloc(sizeof(sprite_t));
	test_limite_droite_param(sprite,SCREEN_WIDTH+10,40,9,7);
	print_sprite(sprite);
	}
	
	
void test_sprites_collide_param(sprite_t *sp1, sprite_t *sp2,world_t *world){
	int s = sprites_collide(sp1,sp2,world);
	if (s==1){
		printf("collision detected");
		printf("\n");
	}
	else{
		printf("no collision");
		printf("\n");
	}
	}
	
void test_sprites_collide(){
	world_t world;
	sprite_t *sp1=malloc(sizeof(sprite_t));
	sprite_t *sp2=malloc(sizeof(sprite_t));
	init_sprite(sp1,4,4,10,11);
	init_sprite(sp2,30,40,10,11);
	test_sprites_collide_param(sp1,sp2,&world);
	init_sprite(sp1,4,4,10,11);
	init_sprite(sp2,4,4,10,11);
	test_sprites_collide_param(sp1,sp2,&world);
	}
	
	

void test_handle_sprites_collision_param(sprite_t *sp1, sprite_t *sp2,world_t *world, int make_disappear){
	handle_sprites_collision(sp1,sp2,world,make_disappear);
	
	}	


void test_handle_sprites_collision(){
	world_t world;
	sprite_t *sp1=malloc(sizeof(sprite_t));
	sprite_t *sp2=malloc(sizeof(sprite_t));
	init_sprite(sp1,4,4,10,11);
	init_sprite(sp2,4,4,10,11);
	test_handle_sprites_collision_param(sp1,sp2,&world,0);
	init_sprite(sp1,4,4,10,11);
	init_sprite(sp2,4,4,10,11);
	test_handle_sprites_collision_param(sp1,sp2,&world,1);
	}



void test_init_walls_param(world_t *world){
	init_walls(world);
	 }

void test_init_walls(){
	world_t world;
	test_init_walls_param(&world);
	for (int i = 0; i < 7; i++) {
        sprite_t sprite = world.t_mur[i];
        printf("Mur %d : x=%d, y=%d, width=%d, height=%d\n",
               i+1, sprite.x, sprite.y, sprite.w, sprite.h);
    	}
}



void test_update_walls_param(world_t *world){
	update_walls(world);
	}

void test_update_walls(){
	world_t world;
	world.vy = 10;
	test_update_walls_param(&world);
    	for (int i = 0; i < 7; i++) {
        sprite_t sprite = world.t_mur[i];
        printf("Mur %d : y=%d\n", i, sprite.y);
    }
	

}

int main(int argc , char **argv )
{
	
	test_init_sprite();
	test_limite_gauche();
	test_limite_droite();
	test_sprites_collide();
	test_handle_sprites_collision();
	test_init_walls();
	test_update_walls();
	
	return 0;
}
