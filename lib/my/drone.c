/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** drone
*/

#include "../../include/my.h"
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderTexture.h>

static void init_drone_textures(drone_t *d)
{
    d->texture = sfTexture_createFromFile("./sprite/drone.png", NULL);
    d->expl_texture =
        sfTexture_createFromFile("./sprite/explosion3.png", NULL);
    d->sprite = sfSprite_create();
    d->expl_sprite = sfSprite_create();
    sfSprite_setTexture(d->sprite, d->texture, sfTrue);
    sfSprite_setTexture(d->expl_sprite, d->expl_texture, sfTrue);
}

static void init_drone_rect(drone_t *d)
{
    sfVector2u size;

    size = sfTexture_getSize(d->texture);
    d->rect.width = size.x / 3;
    d->rect.height = size.y;
    d->rect.left = 0;
    d->rect.top = 0;
    sfSprite_setTextureRect(d->sprite, d->rect);
}

static void init_drone_transform(drone_t *d)
{
    d->pos = (sfVector2f){800, 300};
    d->anim_clock = sfClock_create();
    d->respawn_clock = sfClock_create();
    d->alive = 1;
    sfSprite_setScale(d->sprite, (sfVector2f){0.4f, 0.4f});
    sfSprite_setScale(d->expl_sprite, (sfVector2f){0.3f, 0.3f});
    sfSprite_setPosition(d->sprite, d->pos);
    d->move_clock = NULL;
    d->dir_clock = NULL;
    d->dir = (sfVector2f){0.0f, 0.0f};
    d->base_speed = 0.0f;
    d->speed = 0.0f;
    d->deaths = 0;
    d->zone.left = 200.0f;
    d->zone.top = 150.0f;
    d->zone.width = 950.0f - 200.0f;
    d->zone.height = 400.0f - 150.0f;
}

drone_t create_drone(void)
{
    drone_t d;

    init_drone_textures(&d);
    init_drone_rect(&d);
    init_drone_transform(&d);
    return (d);
}

void kill_drone(drone_t *d)
{
    d->alive = 0;
    sfSprite_setPosition(d->expl_sprite, d->pos);
    sfClock_restart(d->respawn_clock);
    if (d->base_speed > 0.0f) {
        d->deaths++;
        d->speed = d->base_speed + 70.0f * d->deaths;
    }
}

void update_respawn(drone_t *d)
{
    sfTime elapsed;
    int min_x = (int)d->zone.left;
    int max_x = (int)(d->zone.left + d->zone.width);
    int min_y = (int)d->zone.top;
    int max_y = (int)(d->zone.top + d->zone.height);

    if (d->alive)
        return;
    elapsed = sfClock_getElapsedTime(d->respawn_clock);
    if (elapsed.microseconds <= 400000)
        return;
    d->alive = 1;
    d->pos.x = min_x + rand() % (max_x - min_x);
    d->pos.y = min_y + rand() % (max_y - min_y);
    sfSprite_setPosition(d->sprite, d->pos);
    d->rect.left = 0;
    sfSprite_setTextureRect(d->sprite, d->rect);
}
