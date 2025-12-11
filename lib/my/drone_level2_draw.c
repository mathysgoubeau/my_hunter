/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** drone_level2 draw & shoot
*/

#include "../../include/my.h"
#include <SFML/Graphics.h>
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

static void draw_lives2(struct level2_data_s *data)
{
    if (data->lives > 0 && data->life_rect.width > 0)
        sfRenderWindow_drawSprite(data->window, data->life_sprite, NULL);
}

static void apply_miss2(struct level2_data_s *data)
{
    if (data->lives <= 0)
        return;
    data->lives--;
    if (data->life_rect.width >= data->life_unit_width)
        data->life_rect.width -= data->life_unit_width;
    sfSprite_setTextureRect(data->life_sprite, data->life_rect);
    if (data->lives <= 0) {
        data->game_over = 1;
        sfRenderWindow_close(data->window);
    }
}

void handle_level2_shot(struct level2_data_s *data, sfVector2i *mouse)
{
    int hit;
    char buffer[32];

    if (!data->drone.alive)
        return;
    hit = click_on_drone(mouse, &data->drone);
    if (!hit) {
        apply_miss2(data);
        return;
    }
    kill_drone(&data->drone);
    data->kills++;
    data->score += 100;
    if (!data->score_text)
        return;
    snprintf(buffer, sizeof(buffer), "Score: %d", data->score);
    sfText_setString(data->score_text, buffer);
}

static void draw_background_and_drone(struct level2_data_s *data)
{
    sfSprite *drone_sprite;

    sfRenderWindow_clear(data->window, sfWhite);
    sfRenderWindow_drawSprite(data->window, data->background_sprite, NULL);
    if (data->drone.alive)
        drone_sprite = data->drone.sprite;
    else
        drone_sprite = data->drone.expl_sprite;
    sfRenderWindow_drawSprite(data->window, drone_sprite, NULL);
    if (data->flash_visible)
        sfRenderWindow_drawSprite(data->window, data->flash_sprite, NULL);
}

static void draw_ui(struct level2_data_s *data)
{
    sfRenderWindow_drawSprite(data->window, data->weapon_sprite, NULL);
    sfRenderWindow_drawSprite(data->window, data->sight_sprite, NULL);
    if (data->score_text)
        sfRenderWindow_drawText(data->window, data->score_text, NULL);
    draw_lives2(data);
    sfRenderWindow_display(data->window);
}

void draw_level2(struct level2_data_s *data)
{
    draw_background_and_drone(data);
    draw_ui(data);
}
