/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** drone_level2 destroy resources
*/

#include "../../include/my.h"
#include <stdlib.h>
#include <stdio.h>

struct level2_data_s {
    sfRenderWindow *window;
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
    int lives;
    sfTexture *life_texture;
    sfSprite *life_sprite;
    sfIntRect life_rect;
    int life_unit_width;
    int game_over;
};

static void destroy_sprites_and_textures(struct level2_data_s *data)
{
    if (data->background_sprite)
        sfSprite_destroy(data->background_sprite);
    if (data->background_texture)
        sfTexture_destroy(data->background_texture);
    if (data->weapon_sprite)
        sfSprite_destroy(data->weapon_sprite);
    if (data->weapon_texture)
        sfTexture_destroy(data->weapon_texture);
    if (data->sight_sprite)
        sfSprite_destroy(data->sight_sprite);
    if (data->sight_texture)
        sfTexture_destroy(data->sight_texture);
    if (data->flash_sprite)
        sfSprite_destroy(data->flash_sprite);
    if (data->flash_texture)
        sfTexture_destroy(data->flash_texture);
    if (data->life_sprite)
        sfSprite_destroy(data->life_sprite);
    if (data->life_texture)
        sfTexture_destroy(data->life_texture);
}

static void destroy_texts(struct level2_data_s *data)
{
    if (data->score_text)
        sfText_destroy(data->score_text);
    if (data->font)
        sfFont_destroy(data->font);
}

void destroy_level2_resources(struct level2_data_s *data)
{
    destroy_sprites_and_textures(data);
    destroy_texts(data);
}
