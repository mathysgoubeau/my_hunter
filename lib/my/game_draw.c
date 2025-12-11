/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** game draw
*/

#include "../../include/my.h"
#include <SFML/Graphics.h>
#include <SFML/Audio.h>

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

static void draw_background_and_drone(struct game_data_s *data)
{
    sfSprite *drone_sprite;

    sfRenderWindow_clear(data->menu, sfWhite);
    sfRenderWindow_drawSprite(
        data->menu,
        data->background_sprite,
        NULL
    );
    if (data->drone.alive)
        drone_sprite = data->drone.sprite;
    else
        drone_sprite = data->drone.expl_sprite;
    sfRenderWindow_drawSprite(data->menu, drone_sprite, NULL);
}

static void draw_flash_weapon_sight(struct game_data_s *data)
{
    if (data->flash_visible)
        sfRenderWindow_drawSprite(
            data->menu,
            data->flash_sprite,
            NULL
        );
    sfRenderWindow_drawSprite(
        data->menu,
        data->weapon_sprite,
        NULL
    );
    sfRenderWindow_drawSprite(
        data->menu,
        data->sight_sprite,
        NULL
    );
}

static void draw_score_and_life(struct game_data_s *data)
{
    if (data->score_text)
        sfRenderWindow_drawText(
            data->menu,
            data->score_text,
            NULL
        );
    if (data->lives > 0)
        sfRenderWindow_drawSprite(
            data->menu,
            data->life_sprite,
            NULL
        );
}

static void draw_hud(struct game_data_s *data)
{
    draw_flash_weapon_sight(data);
    draw_score_and_life(data);
}

void draw_game(struct game_data_s *data)
{
    draw_background_and_drone(data);
    draw_hud(data);
    sfRenderWindow_display(data->menu);
}
