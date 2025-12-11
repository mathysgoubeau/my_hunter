/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** game logic (shot, events, update, end)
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

static void apply_miss(struct game_data_s *data)
{
    if (data->lives <= 0)
        return;
    data->lives--;
    if (data->life_rect.width >= data->life_unit_width)
        data->life_rect.width -= data->life_unit_width;
    sfSprite_setTextureRect(data->life_sprite, data->life_rect);
    if (data->lives == 0) {
        data->game_over = 1;
        sfRenderWindow_close(data->menu);
    }
}

static void update_score_after_hit(struct game_data_s *data)
{
    char buf[32];

    data->kills++;
    data->score += 100;
    if (!data->score_text)
        return;
    snprintf(buf, sizeof(buf), "Score: %d", data->score);
    sfText_setString(data->score_text, buf);
}

static void check_level2_transition(struct game_data_s *data)
{
    if (data->kills >= 4)
        data->go_level2 = 1;
}

void handle_shot(struct game_data_s *data, sfVector2i *mouse)
{
    int hit;

    if (!data->drone.alive)
        return;
    hit = click_on_drone(mouse, &data->drone);
    if (!hit) {
        apply_miss(data);
        return;
    }
    kill_drone(&data->drone);
    update_score_after_hit(data);
    check_level2_transition(data);
}

void handle_game_event(struct game_data_s *data)
{
    sfVector2i mouse;

    if (data->event.type == sfEvtClosed) {
        sfRenderWindow_close(data->menu);
        return;
    }
    if (data->event.type == sfEvtMouseButtonPressed) {
        mouse = sfMouse_getPositionRenderWindow(data->menu);
        data->flash_visible = 1;
        handle_shot(data, &mouse);
    } else {
        data->flash_visible = 0;
    }
}

void update_game_state(struct game_data_s *data)
{
    sfVector2i mouse;
    sfVector2f pos;

    mouse = sfMouse_getPositionRenderWindow(data->menu);
    pos.x = (float)mouse.x;
    pos.y = (float)mouse.y;
    sfSprite_setPosition(data->sight_sprite, pos);
    sfRenderWindow_setMouseCursorVisible(data->menu, sfFalse);
    animate_drone(&data->drone);
    update_respawn(&data->drone);
}

void handle_game_end(
    struct game_data_s *data,
    sfRenderWindow *menu
)
{
    if (data->game_over) {
        game_over_screen(data->score);
        return;
    }
    if (data->go_level2) {
        sfRenderWindow_close(data->menu);
        level_2(menu, data->score);
    }
}
