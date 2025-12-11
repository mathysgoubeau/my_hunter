/*
** EPITECH PROJECT, 2025
** my.h
** File description:
** Global structures & prototypes
*/

#ifndef MY_H_
    #define MY_H_

    #include <SFML/Graphics.h>
    #include <SFML/Window.h>
    #include <SFML/System.h>
    #include <SFML/Graphics/Rect.h>
    #include <SFML/System/Clock.h>
    #include <stdlib.h>
    #include <stdio.h>

typedef struct drone_s {
    sfSprite *sprite;
    sfSprite *expl_sprite;
    sfTexture *texture;
    sfTexture *expl_texture;
    sfIntRect rect;
    sfClock *anim_clock;
    sfClock *respawn_clock;
    sfVector2f pos;
    int alive;
    sfClock *move_clock;
    sfClock *dir_clock;
    sfVector2f dir;
    float speed;
    float base_speed;
    int deaths;
    sfFloatRect zone;
} drone_t;
typedef struct menu_data_s {
    sfRenderWindow *menu;
    sfEvent event;
    sfTexture *menu_texture;
    sfSprite *menu_sprite;
    sfTexture *play_texture;
    sfSprite *play_sprite;
    sfTexture *exit_texture;
    sfSprite *exit_sprite;
    sfTexture *title_texture;
    sfSprite *title_sprite;
    sfTexture *play2_texture;
    sfSprite *play2_sprite;
    sfTexture *exit2_texture;
    sfSprite *exit2_sprite;
} menu_data_t;
int create_sprite(void);
int create_menu(void);
void game_fonction(sfRenderWindow *menu, sfEvent event);
void if_click_start(
    sfRenderWindow *menu,
    sfEvent event,
    sfSprite *my_sprite_play
);
void if_click_exit(
    sfRenderWindow *menu,
    sfEvent event,
    sfSprite *my_sprite_exit
);
void flash_spawn(sfEvent event, int *flash_visible);
void setup_sprites(
    sfSprite *sprite02,
    sfSprite *sprite_w,
    sfSprite *sprite_v,
    sfSprite *sprite_flash
);
void apply_textures(
    sfSprite *sprite02,
    sfSprite *sprite_w,
    sfSprite *sprite_v,
    sfSprite *sprite_flash
);
drone_t create_drone(void);
void animate_drone(drone_t *d);
void update_respawn(drone_t *d);
int click_on_drone(sfVector2i *mouse, drone_t *d);
void kill_drone(drone_t *d);
sfVector2f random_dir(void);
void init_drone_level2(drone_t *d);
void update_drone_level2(drone_t *d);
struct level2_data_s;
void init_level2_resources(struct level2_data_s *data);
void handle_level2_shot(
    struct level2_data_s *data,
    sfVector2i *mouse
);
void update_level2_drone_and_cursor(struct level2_data_s *data);
void draw_level2(struct level2_data_s *data);
void destroy_level2_resources(struct level2_data_s *data);
int level_2(sfRenderWindow *window, int start_score);
struct game_data_s;
void init_game(struct game_data_s *data, sfRenderWindow *menu);
void handle_game_event(struct game_data_s *data);
void update_game_state(struct game_data_s *data);
void draw_game(struct game_data_s *data);
void handle_game_end(
    struct game_data_s *data,
    sfRenderWindow *menu
);
void game_over_screen(int score);

#endif
