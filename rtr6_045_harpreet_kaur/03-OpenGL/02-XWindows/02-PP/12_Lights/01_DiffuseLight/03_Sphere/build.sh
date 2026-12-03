g++ -c Sphere.cpp -o Sphere.o
g++ -c -o OGL.o OGL.cpp
g++ -o OGL OGL.o Sphere.o -lX11 -lGL -lGLEW
