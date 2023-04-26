##
## EPITECH PROJECT, 2023
## B-OOP-400-LIL-4-1-bsraytracer-victor.braun
## File description:
## Makefile
##

SRC     =	main.cpp	\
			Vector2D.cpp \
			Vector3D.cpp \
			RayTracer.cpp \
			Camera.cpp \
			Scene.cpp \
			Shape.cpp \
			DirectionalLight.cpp \
			Color.cpp \
			Intersection.cpp \
			PointLight.cpp \

OBJ     =	$(SRC:.cpp=.o)

NAME    =   bsraytracer

LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system

CFLAGS = -g -std=c++20 -Wall -Wextra -Werror

all:    $(NAME)

$(NAME):    $(OBJ)
			g++ -o $(NAME) $(OBJ) $(LDLIBS)

clean :
	        rm -f $(OBJ)

fclean :	 clean
			rm -f $(NAME)

re : 		fclean all

debug:  	$(OBJ)
			g++ -g -o $(NAME) $(OBJ) $(LDLIBS)
