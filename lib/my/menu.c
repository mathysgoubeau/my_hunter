/*
** EPITECH PROJECT, 2025
** G-MUL-100-MAR-1-1-myhunter-9
** File description:
** menu
*/

#include "../../include/my.h"
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderTexture.h>

void if_click_start(
    sfRenderWindow *menu,
    sfEvent event,
    sfSprite *my_sprite_play
)
{
    sfVector2i mouse = sfMouse_getPositionRenderWindow(menu);
    sfFloatRect bounds = sfSprite_getGlobalBounds(my_sprite_play);

    if (sfFloatRect_contains(&bounds, mouse.x, mouse.y)) {
        if (event.type == sfEvtMouseButtonPressed)
            sfSprite_setScale(my_sprite_play, (sfVector2f){0.38f, 0.38f});
        if (event.type == sfEvtMouseButtonReleased) {
            sfSprite_setScale(my_sprite_play, (sfVector2f){0.40f, 0.40f});
            game_fonction(menu, event);
        }
    }
}

void if_click_exit(
    sfRenderWindow *menu,
    sfEvent event,
    sfSprite *my_sprite_exit
)
{
    sfVector2i mouse = sfMouse_getPositionRenderWindow(menu);
    sfFloatRect bounds = sfSprite_getGlobalBounds(my_sprite_exit);

    if (sfFloatRect_contains(&bounds, mouse.x, mouse.y)) {
        if (event.type == sfEvtMouseButtonPressed)
            sfSprite_setScale(my_sprite_exit, (sfVector2f){0.38f, 0.38f});
        if (event.type == sfEvtMouseButtonReleased) {
            sfSprite_setScale(my_sprite_exit, (sfVector2f){0.40f, 0.40f});
            sfRenderWindow_close(menu);
        }
    }
}

void hover_play(
    sfRenderWindow *menu,
    sfSprite *my_sprite_play,
    sfTexture *my_play,
    sfTexture *my_play2
)
{
    sfVector2i mouse = sfMouse_getPositionRenderWindow(menu);
    sfFloatRect bounds = sfSprite_getGlobalBounds(my_sprite_play);

    if (sfFloatRect_contains(&bounds, mouse.x, mouse.y))
        sfSprite_setTexture(my_sprite_play, my_play2, sfTrue);
    else
        sfSprite_setTexture(my_sprite_play, my_play, sfTrue);
}

void hover_exit(
    sfRenderWindow *menu,
    sfSprite *my_sprite_exit,
    sfTexture *my_exit,
    sfTexture *my_exit2
)
{
    sfVector2i mouse = sfMouse_getPositionRenderWindow(menu);
    sfFloatRect bounds = sfSprite_getGlobalBounds(my_sprite_exit);

    if (sfFloatRect_contains(&bounds, mouse.x, mouse.y))
        sfSprite_setTexture(my_sprite_exit, my_exit2, sfTrue);
    else
        sfSprite_setTexture(my_sprite_exit, my_exit, sfTrue);
}

static void load_textures_and_sprites(menu_data_t *d)
{
    d->menu_texture =
        sfTexture_createFromFile("./sprite/menu2.png", NULL);
    d->menu_sprite = sfSprite_create();
    d->play_texture =
        sfTexture_createFromFile("./sprite/play.png", NULL);
    d->play_sprite = sfSprite_create();
    d->exit_texture =
        sfTexture_createFromFile("./sprite/exit.png", NULL);
    d->exit_sprite = sfSprite_create();
    d->title_texture =
        sfTexture_createFromFile("./sprite/title.png", NULL);
    d->title_sprite = sfSprite_create();
    d->play2_texture =
        sfTexture_createFromFile("./sprite/play2.png", NULL);
    d->play2_sprite = sfSprite_create();
    d->exit2_texture =
        sfTexture_createFromFile("./sprite/exit2.png", NULL);
    d->exit2_sprite = sfSprite_create();
}

static void setup_transforms(menu_data_t *d)
{
    sfVector2u s = sfTexture_getSize(d->play_texture);
    sfVector2u so = sfTexture_getSize(d->exit_texture);

    sfSprite_setOrigin(d->play_sprite, (sfVector2f){s.x / 2, s.y / 2});
    sfSprite_setOrigin(d->exit_sprite, (sfVector2f){so.x / 2, so.y / 2});
    sfSprite_setScale(d->play_sprite, (sfVector2f){0.40f, 0.40f});
    sfSprite_setScale(d->exit_sprite, (sfVector2f){0.40f, 0.40f});
    sfSprite_setScale(d->play2_sprite, (sfVector2f){0.40f, 0.40f});
    sfSprite_setScale(d->exit2_sprite, (sfVector2f){0.40f, 0.40f});
    sfSprite_setScale(d->title_sprite, (sfVector2f){0.5f, 0.5f});
    sfSprite_setPosition(d->play_sprite, (sfVector2f){450, 750});
    sfSprite_setPosition(d->exit_sprite, (sfVector2f){1050, 750});
    sfSprite_setPosition(d->title_sprite, (sfVector2f){400, 0});
    sfSprite_setPosition(d->play2_sprite, (sfVector2f){450, 750});
    sfSprite_setPosition(d->exit2_sprite, (sfVector2f){1050, 750});
}

static void setup_textures(menu_data_t *d)
{
    sfSprite_setTexture(d->menu_sprite, d->menu_texture, sfTrue);
    sfSprite_setTexture(d->play_sprite, d->play_texture, sfTrue);
    sfSprite_setTexture(d->exit_sprite, d->exit_texture, sfTrue);
    sfSprite_setTexture(d->title_sprite, d->title_texture, sfTrue);
    sfSprite_setTexture(d->play2_sprite, d->play2_texture, sfTrue);
    sfSprite_setTexture(d->exit2_sprite, d->play2_texture, sfTrue);
}

static void handle_events(menu_data_t *d)
{
    sfRenderWindow *win = d->menu;

    while (sfRenderWindow_pollEvent(win, &d->event)) {
        if (d->event.type == sfEvtClosed)
            sfRenderWindow_close(win);
        if_click_start(win, d->event, d->play_sprite);
        if_click_exit(win, d->event, d->exit_sprite);
    }
}

static void menu_loop(menu_data_t *d)
{
    sfRenderWindow *win = d->menu;

    while (sfRenderWindow_isOpen(win)) {
        handle_events(d);
        sfRenderWindow_clear(win, sfWhite);
        hover_play(win, d->play_sprite, d->play_texture, d->play2_texture);
        hover_exit(win, d->exit_sprite, d->exit_texture, d->exit2_texture);
        sfRenderWindow_drawSprite(win, d->menu_sprite, NULL);
        sfRenderWindow_drawSprite(win, d->play_sprite, NULL);
        sfRenderWindow_drawSprite(win, d->exit_sprite, NULL);
        sfRenderWindow_drawSprite(win, d->title_sprite, NULL);
        sfRenderWindow_display(win);
    }
}

int create_menu(void)
{
    menu_data_t data = {0};
    sfVideoMode mode = (sfVideoMode){1500, 1080, 32};
    unsigned int style = sfResize | sfClose;

    data.menu = sfRenderWindow_create(mode, "my_hunter", style, NULL);
    load_textures_and_sprites(&data);
    setup_transforms(&data);
    setup_textures(&data);
    menu_loop(&data);
    return (0);
}
