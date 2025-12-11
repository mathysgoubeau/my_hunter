/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** game_over screen
*/

#include "../../include/my.h"
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include <SFML/System.h>
#include <stdio.h>

struct game_over_s {
    sfRenderWindow *window;
    sfTexture *bg_texture;
    sfSprite *bg_sprite;
    sfTexture *restart_texture;
    sfSprite *restart_sprite;
    sfFont *font;
    sfText *score_text;
};

static void init_game_over_struct(struct game_over_s *go)
{
    go->window = NULL;
    go->bg_texture = NULL;
    go->bg_sprite = NULL;
    go->restart_texture = NULL;
    go->restart_sprite = NULL;
    go->font = NULL;
    go->score_text = NULL;
}

static int init_window(struct game_over_s *go)
{
    sfVideoMode mode = (sfVideoMode){1500, 1080, 32};

    go->window = sfRenderWindow_create(
        mode,
        "Game Over",
        sfResize | sfClose,
        NULL
    );
    if (!go->window)
        return 0;
    return 1;
}

static int init_background(struct game_over_s *go)
{
    go->bg_texture = sfTexture_createFromFile("./sprite/bgfin.png", NULL);
    if (!go->bg_texture)
        return 0;
    go->bg_sprite = sfSprite_create();
    if (!go->bg_sprite)
        return 0;
    sfSprite_setTexture(go->bg_sprite, go->bg_texture, sfTrue);
    return 1;
}

static int init_restart(struct game_over_s *go)
{
    go->restart_texture =
        sfTexture_createFromFile("./sprite/restart.png", NULL);
    if (!go->restart_texture)
        return 0;
    go->restart_sprite = sfSprite_create();
    if (!go->restart_sprite)
        return 0;
    sfSprite_setTexture(go->restart_sprite, go->restart_texture, sfTrue);
    sfSprite_setScale(go->restart_sprite, (sfVector2f){0.4f, 0.4f});
    sfSprite_setPosition(go->restart_sprite, (sfVector2f){550.0f, 365.0f});
    return 1;
}

static void init_score_text(struct game_over_s *go, int score)
{
    char buffer[64];

    go->font = sfFont_createFromFile("./sprite/font.ttf");
    go->score_text = sfText_create();
    if (!go->font || !go->score_text)
        return;
    snprintf(buffer, sizeof(buffer), "Score : %d", score);
    sfText_setFont(go->score_text, go->font);
    sfText_setCharacterSize(go->score_text, 50);
    sfText_setFillColor(go->score_text, sfWhite);
    sfText_setPosition(go->score_text, (sfVector2f){50.0f, 50.0f});
    sfText_setString(go->score_text, buffer);
}

static void destroy_game_over(struct game_over_s *go)
{
    if (go->bg_sprite)
        sfSprite_destroy(go->bg_sprite);
    if (go->bg_texture)
        sfTexture_destroy(go->bg_texture);
    if (go->restart_sprite)
        sfSprite_destroy(go->restart_sprite);
    if (go->restart_texture)
        sfTexture_destroy(go->restart_texture);
    if (go->score_text)
        sfText_destroy(go->score_text);
    if (go->font)
        sfFont_destroy(go->font);
    if (go->window)
        sfRenderWindow_destroy(go->window);
}

static void draw_game_over(struct game_over_s *go)
{
    sfRenderWindow_drawSprite(go->window, go->bg_sprite, NULL);
    sfRenderWindow_drawSprite(go->window, go->restart_sprite, NULL);
    if (go->score_text)
        sfRenderWindow_drawText(go->window, go->score_text, NULL);
}

static void handle_event(
    struct game_over_s *go,
    sfEvent *event,
    int *running,
    int *restart
)
{
    sfVector2i mouse;
    sfFloatRect bounds;

    if (event->type == sfEvtClosed ||
        (event->type == sfEvtKeyPressed &&
            event->key.code == sfKeyEscape)) {
        *running = 0;
        return;
    }
    if (event->type == sfEvtMouseButtonPressed &&
        go->restart_sprite != NULL) {
        mouse = sfMouse_getPositionRenderWindow(go->window);
        bounds = sfSprite_getGlobalBounds(go->restart_sprite);
        if (sfFloatRect_contains(&bounds,
                (float)mouse.x, (float)mouse.y)) {
            *running = 0;
            *restart = 1;
        }
    }
}

static void game_over_loop(struct game_over_s *go, int *restart)
{
    sfEvent event;
    int running = 1;

    while (running && sfRenderWindow_isOpen(go->window)) {
        while (sfRenderWindow_pollEvent(go->window, &event))
            handle_event(go, &event, &running, restart);
        sfRenderWindow_clear(go->window, sfBlack);
        draw_game_over(go);
        sfRenderWindow_display(go->window);
    }
}

void game_over_screen(int score)
{
    struct game_over_s go;
    int restart = 0;

    init_game_over_struct(&go);
    if (!init_window(&go))
        return;
    if (!init_background(&go) || !init_restart(&go)) {
        destroy_game_over(&go);
        return;
    }
    init_score_text(&go, score);
    game_over_loop(&go, &restart);
    destroy_game_over(&go);
    if (restart)
        create_menu();
}
