##
## EPITECH PROJECT, 2023
## Makefile
## File description:
## Makefile
##

SRC	=	src/Main.cpp \
		src/Vector.cpp \

OBJ	=	$(SRC:.cpp=.o)

NAME = 	raytracer

CXXFLAGS = -Wall -Wextra -Werror

all: 	build

build:     $(OBJ)
	g++ -o $(NAME) $(OBJ) $(CXXFLAGS)

%.o: %.cpp
	g++ $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re:	fclean all
