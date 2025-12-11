/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** game main loop
*/

#include "../../include/my.h"
#include <SFML/Graphics.h>
#include <SFML/Audio.h>
#include <stdio.h>

struct game_data_s {
    sfRenderWindow *menu;
    sfEvent event;
    drone_t drone;
    int kills;
    int flash_visible;
    sfTexture *background_texture;
    sfSprite *background_sprite;
    sfTexture *weapon_texture;
    sfSprite *weapon_sprite;
    sfTexture *sight_texture;
    sfSprite *sight_sprite;
    sfTexture *flash_texture;
    sfSprite *flash_sprite;
    int score;
    sfFont *font;
    sfText *score_text;
    int go_level2;
    int lives;
    sfTexture *life_texture;
    sfSprite *life_sprite;
    sfIntRect life_rect;
    int life_unit_width;
    int game_over;
};

void game_fonction(sfRenderWindow *menu, sfEvent event)
{
    struct game_data_s data;

    (void)event;
    init_game(&data, menu);
    while (sfRenderWindow_isOpen(data.menu)
        && !data.go_level2
        && !data.game_over) {
        while (sfRenderWindow_pollEvent(data.menu, &data.event))
            handle_game_event(&data);
        update_game_state(&data);
        draw_game(&data);
    }
    handle_game_end(&data, menu);
}
