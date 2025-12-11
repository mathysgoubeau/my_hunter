#
## EPITECH PROJECT, 2025
## my_ls
## File description:
## Makefile
#

SRC = lib/my/game_fonction.c lib/my/menu.c lib/my/drone.c lib/my/drone_utils.c lib/my/drone_level2.c lib/my/game_over.c lib/my/drone_level2_draw.c lib/my/drone_level2_destroy.c lib/my/drone_level2_update.c lib/my/drone_level2_init.c lib/my/game_draw.c lib/my/game_init.c lib/my/game_logic.c
OBJ = $(SRC:.c=.o)
NAME = libmy.a 

all    :    $(NAME)

$(NAME):
	clang -c $(SRC) -I/opt/homebrew/include -L/opt/homebrew/lib -lcsfml-graphics -lcsfml-window -lcsfml-system
	ar rc libmy.a *.o
	clang -o my_hunter my_hunter.c -I/opt/homebrew/include -L/opt/homebrew/lib -lcsfml-graphics -lcsfml-window -lcsfml-system -lcsfml-audio -I/opt/homebrew/include -L/opt/homebrew/lib-I./include/ -L./ -lmy

clean: 
	rm -f *.o
	rm -f *~
	rm -f *Zone.Identifier
	rm -f *.pch

fclean: clean
	rm -f my_hunter libmy.a

re: fclean all 