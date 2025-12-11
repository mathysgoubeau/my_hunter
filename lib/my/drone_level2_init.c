/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** drone_level2 init resources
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

static void init_lives2(struct level2_data_s *data)
{
    sfVector2u size;

    data->lives = 3;
    data->life_texture =
        sfTexture_createFromFile("./sprite/balle.png", NULL);
    if (!data->life_texture)
        return;
    data->life_sprite = sfSprite_create();
    size = sfTexture_getSize(data->life_texture);
    data->life_rect.left = 0;
    data->life_rect.top = 0;
    data->life_rect.height = (int)size.y;
    data->life_rect.width = (int)size.x;
    data->life_unit_width = (int)size.x / 3;
    sfSprite_setTexture(data->life_sprite, data->life_texture, sfTrue);
    sfSprite_setScale(data->life_sprite, (sfVector2f){0.2f, 0.2f});
    sfSprite_setPosition(data->life_sprite, (sfVector2f){20.0f, 70.0f});
    sfSprite_setTextureRect(data->life_sprite, data->life_rect);
}

static void init_textures_and_sprites(struct level2_data_s *data)
{
    data->background_texture =
        sfTexture_createFromFile("./sprite/bg.png", NULL);
    data->weapon_texture =
        sfTexture_createFromFile("./sprite/weapon.png", NULL);
    data->sight_texture =
        sfTexture_createFromFile("./sprite/cible.png", NULL);
    data->flash_texture =
        sfTexture_createFromFile("./sprite/flash.png", NULL);
    data->background_sprite = sfSprite_create();
    data->weapon_sprite = sfSprite_create();
    data->sight_sprite = sfSprite_create();
    data->flash_sprite = sfSprite_create();
    sfSprite_setTexture(data->background_sprite,
        data->background_texture, sfTrue);
    sfSprite_setTexture(data->weapon_sprite,
        data->weapon_texture, sfTrue);
    sfSprite_setTexture(data->sight_sprite,
        data->sight_texture, sfTrue);
    sfSprite_setTexture(data->flash_sprite,
        data->flash_texture, sfTrue);
}

static void init_score(struct level2_data_s *data)
{
    char buffer[32];

    data->font = sfFont_createFromFile("./sprite/font.ttf");
    data->score_text = sfText_create();
    if (!data->font || !data->score_text)
        return;
    sfText_setFont(data->score_text, data->font);
    sfText_setCharacterSize(data->score_text, 40);
    sfText_setFillColor(data->score_text, sfWhite);
    sfText_setPosition(
        data->score_text,
        (sfVector2f){20.0f, 20.0f}
    );
    snprintf(buffer, sizeof(buffer), "Score: %d", data->score);
    sfText_setString(data->score_text, buffer);
}

void init_level2_resources(struct level2_data_s *data)
{
    init_textures_and_sprites(data);
    init_score(data);
    sfSprite_setScale(data->flash_sprite, (sfVector2f){0.4f, 0.4f});
    sfSprite_setScale(data->sight_sprite, (sfVector2f){0.15f, 0.15f});
    sfSprite_setScale(data->weapon_sprite, (sfVector2f){1.9f, 1.9f});
    sfSprite_setPosition(
        data->weapon_sprite,
        (sfVector2f){500.0f, 650.0f}
    );
    sfSprite_setPosition(
        data->flash_sprite,
        (sfVector2f){550.0f, 520.0f}
    );
    init_lives2(data);
}
