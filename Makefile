##
## EPITECH PROJECT, 2023
## B-PSU-200-PAR-2-1-minishell1-nicolas.nunney
## File description:
## Makefile
##

CC = g++

CPPFLAGS = -Wall -Wextra -std=c++17

SRC_CODE = 	src/Core.cpp	\
			src/DLLoader.cpp	\
			src/entity.cpp	\
			src/Error.cpp	\
			src/nibbler/Maze.cpp	\
			src/nibbler/Nibbler.cpp	\
			src/nibbler/Snake.cpp	\
			src/minesweeper/minesweeper.cpp	\
			src/ncurses/Ncurses.cpp	\
			src/sdl2/SDL2.cpp	\
			src/sdl2/Error.cpp	\

SRC =	src/main.cpp	\
		$(SRC_CODE)


UT_SRC	=	tests/unit_tests.cpp	\
			$(SRC_CODE)

OBJ	=	$(SRC:.cpp=.o)

CFLAGS	=	-Wall -Wextra -fno-gnu-unique

CPPFLAGS	=	-I include/

LDFLAGS =

LDLIBS	=	-ldl -lncurses -lSDL2 -lSDL2_ttf -lSDL2_image

LIBNAME	=

CS_CLEAN = *.log

UT_BIN	=	unit_test

UT_FLAGS	=	--coverage -lcriterion

UT_CLEAN	=	*.gc*

VAL_CLEAN	=	vgcore*

CS_REPORT	=	coding-style-reports.log

NAME	=	arcade

RM	=	rm -f

all:	$(NAME)

## export LD_LIBRARY_PATH=.
$(NAME):	$(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(LDFLAGS) $(LDLIBS)

clean:
	$(RM) $(OBJ)
	$(RM) unit_test-*

fclean:	clean
	$(RM) $(NAME) $(TNAME)
	$(RM) $(NAME)
	$(RM) $(CS_CLEAN)
	$(RM) $(UT_CLEAN)
	$(RM) $(UT_BIN)
	$(RM) $(VAL_CLEAN)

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
	all libb clean fclean re debug coding_style tests_run coverage

.SILENT :
	coding_style