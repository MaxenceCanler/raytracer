##
## EPITECH PROJECT, 2023
## B-OOP-400-LIL-4-1-bsraytracer-victor.braun
## File description:
## Makefile
##

SRC     =	Source/main.cpp	\
			Source/Color/Color.cpp \
			Source/Color/PhongColor.cpp \
			Source/usetools/Vector2D.cpp \
			Source/usetools/Vector3D.cpp \
			Source/usetools/Intersection.cpp \
			Source/usetools/Ray.cpp \
			Source/usetools/tools.cpp \
			Source/Scene/Camera.cpp \
			Source/Scene/Scene.cpp \
			Source/Primitive/Cone.cpp \
			Source/Primitive/Shape.cpp \
			Source/Primitive/Cylinder.cpp \
			Source/Light/DirectionalLight.cpp \
			Source/Light/PointLight.cpp \
			Source/Light/ConeLight.cpp \
			Source/Parser/ConfigParser.cpp \

OBJ     =	$(SRC:.cpp=.o)

NAME    =   raytracer

LDLIBS = -lsfml-graphics -lsfml-window -lsfml-system -lpthread -ltbb -lconfig++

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
