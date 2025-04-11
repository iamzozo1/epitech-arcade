##
## EPITECH PROJECT, 2023
## B-PSU-200-PAR-2-1-minishell1-nicolas.nunney
## File description:
## Makefile
##

CC = g++

CPPFLAGS = -Wall -Wextra -std=c++17 -fno-gnu-unique -I include/

SRC_CODE = 	src/Core.cpp	\
			src/entity.cpp	\
			src/Error.cpp	\
			src/menu/Menu.cpp	\
			src/SafeDirectoryLister.cpp	\

NIBBLER_SRC	=	src/nibbler/Nibbler.cpp	\
				src/nibbler/Maze.cpp	\
				src/nibbler/Snake.cpp	\
				src/entity.cpp	\
				src/Error.cpp	\

MINESWEEPER_SRC	=	src/minesweeper/minesweeper.cpp	\
					src/entity.cpp	\

MENU_SRC = src/menu/Menu.cpp \
           src/entity.cpp \

NCURSES_SRC	=	src/ncurses/Ncurses.cpp	\
				src/Error.cpp	\

OPENGL_SRC	=	src/entity.cpp	\
				src/Error.cpp	\
				src/opengl/OpenGL.cpp	\

SDL2_SRC	=	src/sdl2/SDL2.cpp	\
				src/sdl2/Error.cpp	\
				src/entity.cpp	\
				src/Error.cpp	\

SRC =	src/main.cpp	\
        $(SRC_CODE)

UT_SRC	=	tests/unit_tests.cpp	\
            $(SRC_CODE)

OBJ	=	$(SRC:.cpp=.o)

CFLAGS	=	-Wall -Wextra -fno-gnu-unique

CPPFLAGS	=	-I include/

LDFLAGS =

LDLIBS	=	-ldl

LIBNAME	=

CS_CLEAN = *.log

UT_BIN	=	unit_test

UT_FLAGS	=	--coverage -lcriterion

UT_CLEAN	=	*.gc*

VAL_CLEAN	=	vgcore*

CS_REPORT	=	coding-style-reports.log

NAME	=	arcade

RM	=	rm -f

LIB	=	lib

LIBS_DIR	=	$(LIB)/graphics

GAMES_DIR	=	$(LIB)/games

all: $(LIBS_DIR) $(GAMES_DIR) $(NAME) libs

core: $(NAME)

games: $(GAMES_DIR)/arcade_nibbler.so $(GAMES_DIR)/arcade_minesweeper.so $(GAMES_DIR)/arcade_menu.so

graphicals: $(LIBS_DIR)/arcade_ncurses.so $(LIBS_DIR)/arcade_opengl.so $(LIBS_DIR)/arcade_sdl2.so

$(LIBS_DIR):
	mkdir -p $(LIBS_DIR)

$(GAMES_DIR):
	mkdir -p $(GAMES_DIR)

libs: $(LIBS_DIR)/arcade_ncurses.so $(LIBS_DIR)/arcade_opengl.so $(LIBS_DIR)/arcade_sdl2.so $(GAMES_DIR)/arcade_nibbler.so $(GAMES_DIR)/arcade_minesweeper.so $(GAMES_DIR)/arcade_menu.so
	cp $(LIBS_DIR)/* $(LIB)
	cp $(GAMES_DIR)/* $(LIB)

$(LIBS_DIR)/arcade_ncurses.so: $(NCURSES_SRC)
	$(CC) -shared -fPIC $(CPPFLAGS) -o $@ $^ -lncurses

$(LIBS_DIR)/arcade_opengl.so: $(OPENGL_SRC)
	$(CC) -shared -fPIC $(CPPFLAGS) -o $@ $^ -lsfml-graphics -lsfml-window -lsfml-system

$(LIBS_DIR)/arcade_sdl2.so: $(SDL2_SRC)
	export SDL_VIDEODRIVER=x11
	$(CC) -shared -fPIC $(CPPFLAGS) -o $@ $^ -lSDL2 -lSDL2_ttf -lSDL2_image

$(GAMES_DIR)/arcade_nibbler.so: $(NIBBLER_SRC)
	$(CC) -shared -fPIC $(CPPFLAGS) -o $@ $^

$(GAMES_DIR)/arcade_minesweeper.so: $(MINESWEEPER_SRC)
	$(CC) -shared -fPIC $(CPPFLAGS) -o $@ $^

$(GAMES_DIR)/arcade_menu.so: $(MENU_SRC)
	$(CC) -shared -fPIC $(CPPFLAGS) -o $@ $^

$(NAME):	$(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS)

$(OPENGL_NAME): $(OPENGL_OBJ)
	mkdir -p lib
	$(CC) -shared -o $(OPENGL_NAME) $(OPENGL_OBJ) $(SFML_LIBS)

clean:
	$(RM) $(OBJ) $(OPENGL_OBJ)
	$(RM) unit_test-*

fclean:	clean
	$(RM) $(NAME) $(TNAME)
	$(RM) $(NAME)
	$(RM) $(CS_CLEAN)
	$(RM) $(UT_CLEAN)
	$(RM) $(UT_BIN)
	$(RM) $(VAL_CLEAN)
	$(RM) $(OPENGL_NAME)
	$(RM) $(LIBS_DIR)/*.so
	$(RM) -r $(GAMES_DIR)

re:	fclean all

valgrind: CPPFLAGS += -g3
valgrind: re

asan:	CC	=	clang -fsanitize=address
asan:	CPPFLAGS += -g3
asan:	re

gdb: valgrind
	gdb -ex "run" -ex "bt full" -ex "detach" -ex "quit" $(NAME)

coding_style:	fclean
	coding-style . . > /dev/null 2>&1
	cat $(CS_REPORT)
	make fclean  > /dev/null 2>&1

tests_run:
	$(CC) -I include/ -o $(UT_BIN) $(UT_SRC) $(UT_FLAGS)
	./$(UT_BIN)

coverage:
	gcovr --exclude tests/

.PHONY:
	all libb clean fclean re debug coding_style tests_run coverage core games graphicals

.SILENT :
	coding_style