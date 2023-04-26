##
## EPITECH PROJECT, 2023
## Makefile
## File description:
## Makefile
##

SRC	=	src/Core/Main.cpp \
		src/Core/Color.cpp \
		src/Core/Intersection.cpp \
		src/Core/Scene.cpp \
		src/Core/Vector3D.cpp \
		src/Core/Vector2D.cpp \
		src/Core/RayTracer.cpp \
		src/Camera/Camera.cpp \
		src/Light/PointLight.cpp \
		src/Light/DirectionalLight.cpp \
		src/Primitive/Shape.cpp \
#		src/Core/Material.cpp \
#		src/Primitive/Cone.cpp \

OBJ	=	$(SRC:.cpp=.o)

NAME = 	raytracer

CXXFLAGS = -Wall -Wextra

all: 	build

build:     $(OBJ)
	g++ -o $(NAME) $(OBJ) $(CXXFLAGS) -lsfml-graphics -lsfml-window -lsfml-system

%.o: %.cpp
	g++ $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re:	fclean all
