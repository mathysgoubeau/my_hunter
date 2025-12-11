/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** drone_level2 main logic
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

sfVector2f random_dir(void)
{
    sfVector2f dir;

    dir.x = (float)((rand() % 200) - 100) / 100.0f;
    dir.y = (float)((rand() % 200) - 100) / 100.0f;
    if (dir.x == 0.0f && dir.y == 0.0f)
        dir.x = 1.0f;
    return dir;
}

void init_drone_level2(drone_t *d)
{
    d->zone.left = 200.0f;
    d->zone.top = 100.0f;
    d->zone.width = 1000.0f;
    d->zone.height = 600.0f;
    d->base_speed = 250.0f;
    d->speed = d->base_speed;
    d->deaths = 0;
    d->dir = random_dir();
    d->move_clock = sfClock_create();
    d->dir_clock = sfClock_create();
    d->pos.x = d->zone.left + d->zone.width / 2.0f;
    d->pos.y = d->zone.top + d->zone.height / 2.0f;
    sfSprite_setPosition(d->sprite, d->pos);
}

static void init_level2(struct level2_data_s *data, int start_score)
{
    sfVideoMode mode = {1500, 1080, 32};

    data->window = sfRenderWindow_create(
        mode,
        "Level 2",
        sfResize | sfClose,
        NULL
    );
    data->drone = create_drone();
    init_drone_level2(&data->drone);
    data->kills = 0;
    data->flash_visible = 0;
    data->score = start_score;
    data->game_over = 0;
    init_level2_resources(data);
}

static void handle_level2_event(struct level2_data_s *data)
{
    sfVector2i mouse;

    if (data->event.type == sfEvtClosed) {
        sfRenderWindow_close(data->window);
        return;
    }
    if (data->event.type == sfEvtMouseButtonPressed) {
        mouse = sfMouse_getPositionRenderWindow(data->window);
        data->flash_visible = 1;
        handle_level2_shot(data, &mouse);
    } else {
        data->flash_visible = 0;
    }
}

static void update_level2_state(struct level2_data_s *data)
{
    update_level2_drone_and_cursor(data);
}

static void level2_loop(struct level2_data_s *data)
{
    while (sfRenderWindow_isOpen(data->window)
        && !data->game_over) {
        while (sfRenderWindow_pollEvent(
                data->window,
                &data->event
        )) {
            handle_level2_event(data);
        }
        update_level2_state(data);
        draw_level2(data);
    }
}

int level_2(sfRenderWindow *window, int start_score)
{
    struct level2_data_s data;

    if (window != NULL)
        sfRenderWindow_close(window);
    init_level2(&data, start_score);
    level2_loop(&data);
    destroy_level2_resources(&data);
    if (data.window)
        sfRenderWindow_destroy(data.window);
    if (data.game_over)
        game_over_screen(data.score);
    return data.score;
}
