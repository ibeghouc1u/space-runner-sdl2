#ifndef __MONDE__H__
#define __MONDE__H__
#include "sdl2-light.h"
#include <stdbool.h>


/**
 * \brief Largeur de l'écran de jeu
 */
#define SCREEN_WIDTH 300

/**
 * \brief Hauteur de SCREEN_WIDTH l'écran de jeu
 */
#define SCREEN_HEIGHT 480

/**
 * \brief Taille d'un vaisseau
 */

#define SHIP_SIZE 32

/**
 * \brief Taille d'un météoritespacecorridor

*/

#define METEORITE_SIZE 32

/**
 * \brief Hauteur de la ligne d'arrivée
 */

#define FINISH_LINE_HEIGHT 10

/**
 * \brief Pas de déplacement horizontal du vaisseau
*/

#define MOVING_STEP 10

/**
  * \brief Vitesse initiale de déplacement vertical des éléments du jeu 
*/

#define INITIAL_SPEED 2

/**
  * \brief nombres des murs 
*/

#define NB_MUR 7




/**
 * \brief Structure représente un sprite du jeu.
*/

struct sprite_s{
    int x; /*!< La position de centre du vaisseau sur ox. */
    int y; /*!< La position de centre du vaisseau sur oy. */
    int h; /*!< La hauteur du vaisseau. */
    int w; /*!< La largeur du vaisseau. */
    int visible;/*!< controler la visibilité de sprite. */
    };
/**
 * \brief Type correspondant à la structure `sprite_s
*/
typedef struct  sprite_s sprite_t;

/**
 * \brief Représentation du monde du jeu
*/

struct world_s{
    sprite_t ship; /*!< Champ correspond au vaisseau */
    int gameover; /*!< Champ indiquant si l'on est à la fin du jeu */

    sprite_t l_darrive; /*!< Champ correspond a la ligne d'arrivée */

    int vy ;/*!< Champ correspond a la vitesse virtical */
    
    sprite_t t_mur[ NB_MUR];/*!< Champ correspond au tableau de murs de météorites */

};
/**
 * \brief Type qui correspond aux données du monde
 */
typedef struct world_s world_t;
/**
 * \brief fonction qui initialise le sprite sprite 
* \param sprite le sprite
 * \param x la position du sprite sur ox
 * \param y la position du sprite sur oy
 * \param w la largeur du sprite
 * \param h la hauteur du sprite
 */
void init_sprite(sprite_t *sprite, int x, int y, int w, int h);
/**
 * \brief La fonction initialise les données du monde du jeu
 * \param world les données du monde
 */
void init_data(world_t * world);
/**
 * \brief La fonction nettoie les données du monde
 * \param world les données du monde
 */


void clean_data(world_t *world);
/**
 * \brief La fonction indique si le jeu est fini en fonction des données du monde
 * \param world les données du monde
 * \return 1 si le jeu est fini, 0 sinon
 */

int is_game_over(world_t *world);

/**
 * \brief La fonction met à jour les données en tenant compte de la physique du monde
 * \param les données du monde
 */

void update_data(world_t *world);
/**
 * \brief La fonction affichera sur la sortie standard (avec des printf) les informations sur le sprite sprite (ses coordonnées, sa hauteur et sa largeur)
 * \param world les données du monde
 */
void print_sprite(sprite_t *sprite);
/**
 * \brief La fonction indique si le vaisseau commence à dépasser la limite a gauche
 * \param sprite le sprite
*/
void limite_gauche(sprite_t *sprite);

/**
 * \brief La fonction indique si le vaisseau commence à dépasser la limite droite
 * \param sprite le sprite
*/
void limite_droite(sprite_t *sprite);

/**
 *\brief La fonction indique qui indique si les deux sprites  sont en collision
 *\param sprite le sprite sp1
 *\param sprite le sprite sp2
 *\return 1 si sont en collision, 0 sinon
 */
int sprites_collide(sprite_t *sp1, sprite_t *sp2,world_t *world);

/**
 *\brief La fonction qui rend la vitesse de déplacement verticale vy dans le monde devient nulle Si les deux sprites sont en collision
 *\param sprite le sprite sp1
 *\param sprite le sprite sp2
 *\param world les données du monde
 *\param world les données du monde
 */
void handle_sprites_collision(sprite_t *sp1, sprite_t *sp2,world_t *world, int make_disappear);
/**
*\brief La fonction  
*\param world les données du monde
 */
void init_walls(world_t *world);
/**
 *\brief La fonction qui mettra à jour la position des murs 
 *\param world les données du monde
 */
void update_walls(world_t *world);




#endif


