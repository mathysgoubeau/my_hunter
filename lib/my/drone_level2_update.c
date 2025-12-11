/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** drone_level2 update (movement + cursor)
*/

#include "../../include/my.h"
#include <SFML/Graphics.h>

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

static void clamp_drone_position(drone_t *d, const sfFloatRect *bounds)
{
    if (d->pos.x < d->zone.left) {
        d->pos.x = d->zone.left;
        d->dir.x *= -1.0f;
    } else if (d->pos.x + bounds->width > d->zone.left + d->zone.width) {
        d->pos.x = d->zone.left + d->zone.width - bounds->width;
        d->dir.x *= -1.0f;
    }
    if (d->pos.y < d->zone.top) {
        d->pos.y = d->zone.top;
        d->dir.y *= -1.0f;
    } else if (d->pos.y + bounds->height > d->zone.top + d->zone.height) {
        d->pos.y = d->zone.top + d->zone.height - bounds->height;
        d->dir.y *= -1.0f;
    }
}

void update_drone_level2(drone_t *d)
{
    sfTime elapsed_move;
    sfTime elapsed_dir;
    sfFloatRect bounds;
    float dt;

    if (!d->alive || !d->move_clock || !d->dir_clock)
        return;
    elapsed_move = sfClock_restart(d->move_clock);
    dt = (float)elapsed_move.microseconds / 1000000.0f;
    elapsed_dir = sfClock_getElapsedTime(d->dir_clock);
    if (elapsed_dir.microseconds > 700000) {
        d->dir = random_dir();
        sfClock_restart(d->dir_clock);
    }
    d->pos.x += d->dir.x * d->speed * dt;
    d->pos.y += d->dir.y * d->speed * dt;
    bounds = sfSprite_getGlobalBounds(d->sprite);
    clamp_drone_position(d, &bounds);
    sfSprite_setPosition(d->sprite, d->pos);
}

void update_level2_drone_and_cursor(struct level2_data_s *data)
{
    sfVector2i mouse;
    sfVector2f pos;

    mouse = sfMouse_getPositionRenderWindow(data->window);
    pos.x = (float)mouse.x;
    pos.y = (float)mouse.y;
    sfSprite_setPosition(data->sight_sprite, pos);
    sfRenderWindow_setMouseCursorVisible(data->window, sfFalse);
    animate_drone(&data->drone);
    update_drone_level2(&data->drone);
    update_respawn(&data->drone);
}
