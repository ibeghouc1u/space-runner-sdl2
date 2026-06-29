#ifndef __TEXTURES__H__
#define __TEXTURES__H__
#include "sdl2-light.h"
#include "monde.h"
#include "sdl2-ttf-light.h"
/**
 * \brief Représentation pour stocker les textures nécessaires à l'affichage graphique
*/

struct resources_s{
    SDL_Texture* background; /*!< Texture liée à l'image du fond de l'écran. */
    SDL_Texture* ship; /*!< Texture liée au vaisseau. */

    SDL_Texture* l_darrive;/*!< Texture liée a la ligne d'arrivée. */

    SDL_Texture* meteorite ;/*!< Texture liée a un météorite . */
    TTF_Font *font; /*!< texture liée a la police.*/

};

/**
 * \brief Type qui correspond aux textures du jeu
*/
typedef struct resources_s resources;
/**
 * \brief La fonction nettoie les textures
 * \param textures les textures
*/

void clean_textures(resources *textures);
/**
 * \brief La fonction initialise les textures nécessaires à l'affichage graphique du jeu
 * \param screen la surface correspondant à l'écran de jeu
 * \param textures les textures du jeu
*/

void init_textures(SDL_Renderer *renderer, resources *textures);
/**
 * \brief La fonction applique la texture du fond sur le renderer lié à l'écran de jeu
 * \param renderer le renderer
 * \param texture la texture liée au fond
*/

void apply_background(SDL_Renderer *renderer, SDL_Texture *texture);
/**
 * \brief fonction qui va appliquer la texture texture associée au sprite sprite sur le renderer renderer à la position indiquée dans le sprite
* \param la texture texture
* \param renderer le renderer

* \param sprite sprite
*/
void apply_sprite(SDL_Renderer *renderer, SDL_Texture *texture, sprite_t *sprite);
/**
* \brief fonction qui va appliquer la texture texture associée au sprite sprite sur le renderer renderer à la position indiquée dans le sprite
* \param la texture texture
* \param renderer le renderer
* \param sprite sprite
*/

//void apply_mur(SDL_Renderer *renderer, SDL_Texture *texture, sprite_t *sprite);
/**
 * \brief La fonction rafraichit l'écran en fonction de l'état des données du monde
 * \param renderer le renderer lié à l'écran de jeu
 * \param world les données du monde
 * \param textures les textures
 */

void refresh_graphics(SDL_Renderer *renderer, world_t *world,resources *textures);
/**
* \brief fonction qui nettoie le jeu: nettoyage de la partie graphique (SDL), nettoyage des textures, nettoyage des données
* \param window la fenêtre du jeu
* \param renderer le renderer
* \param textures les textures
* \param world le monde
*/

void clean(SDL_Window *window, SDL_Renderer * renderer, resources *textures, world_t * world);
/**
 * \brief fonction qui initialise le jeu: initialisation de la partie graphique (SDL), chargement des textures, initialisation des données
 * \param window la fenêtre du jeu
 * \param renderer le renderer
 * \param textures les textures
 * \param world le monde
 */

void init(SDL_Window **window, SDL_Renderer ** renderer, resources *textures, world_t * world);

void apply_walls(SDL_Renderer *renderer, SDL_Texture *texture, sprite_t *t_mur);


/**
 * \brief La fonction initialise l'environnement TTF
*/
void init_ttf();


/**
 * \brief La fonction charge une police
 * \param path le chemin du fichier correpondant à la police
 * \param font_size la taille de la police
 * \return la police chargée
*/

TTF_Font * load_font(const char* path, int font_size);

/**
 * \brief La fonction applique un texte dans une certaine police sur le renderer à une certaine position et avec une certaine dimension
 * \param renderer le renderer
 * \param x abscisse du coin en haut à gauche du texte
 * \param y son abscisse
 * \param w la largeur du message
 * \param h sa hauteur
 * \param text le texte à afficher
 * \param font la police
*/

void apply_text(SDL_Renderer *renderer,int x, int y, int w, int h, const char *text, TTF_Font *font);



/**
 * \brief La fonction nettoie une police en mémoire
 * \param font la police
*/
void clean_font(TTF_Font * font);
#endif
