/**
 * \file main.c
 * \brief Programme principal initial du niveau 1
 * \author Mathieu Constant
 * \version 1.0
 * \date 18 mars 2021
 */
 
#include "monde.h"
#include "sdl2-light.h"
#include"textures.h"





/*------------------- les fonction de la bibliothèque SDL2_TTF_LIGHT-----------*/


void init_ttf(){
    if(TTF_Init()==-1) {
        printf("TTF_Init: %s\n", TTF_GetError());
    }
}



TTF_Font * load_font(const char *path, int font_size){
    TTF_Font *font = TTF_OpenFont(path, font_size);
    if(font == NULL){
        fprintf(stderr, "Erreur pendant chargement font: %s\n", SDL_GetError());
    }
    return font;
}

void apply_text(SDL_Renderer *renderer,int x, int y, int w, int h, const char *text, TTF_Font *font){
    SDL_Color color = { 255, 0, 255 };
    
    SDL_Surface* surface = TTF_RenderText_Solid(font, text, color);
     
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect dstrect2 = {x, y, w, h};
    SDL_RenderCopy(renderer, texture, NULL, &dstrect2);
    
}

void clean_font(TTF_Font * font){
    TTF_CloseFont(font);
}

int main( int argc, char* args[] )
{
    SDL_Event event;
    world_t world;
    resources textures;
    SDL_Renderer *renderer;
    SDL_Window *window;
    

    //initialisation du jeu
    init(&window,&renderer,&textures,&world);
    
    
    while(!is_game_over(&world)){ //tant que le jeu n'est pas fini
    	
        
        //gestion des évènements
        handle_events(&event,&world);
      
       
        

	
        
        //mise à jour des données liée à la physique du monde
        update_data(&world);
       
        
        
        //rafraichissement de l'écran
        refresh_graphics(renderer,&world,&textures);
      
         
 
    
    	
        
        // pause de 10 ms pour controler la vitesse de rafraichissement
        pause(10);
    }
   
    SDL_Delay(3000);   //le jeux se ferme dans 3 min après la  la détection de la fin de la partie.
      
    //nettoyage final
    clean(window,renderer,&textures,&world);
        
    
    
    return 0;
}
