/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** drone_utils
*/

#include "../../include/my.h"
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderTexture.h>

void animate_drone(drone_t *d)
{
    if (sfClock_getElapsedTime(d->anim_clock).microseconds > 80000) {
        d->rect.left += d->rect.width;
        if (d->rect.left >= d->rect.width * 1)
            d->rect.left = 0;
        sfSprite_setTextureRect(d->sprite, d->rect);
        sfClock_restart(d->anim_clock);
    }
}

int click_on_drone(sfVector2i *mouse, drone_t *d)
{
    sfFloatRect bounds = sfSprite_getGlobalBounds(d->sprite);

    if (sfFloatRect_contains(&bounds, mouse->x, mouse->y))
        return (1);
    return (0);
}
