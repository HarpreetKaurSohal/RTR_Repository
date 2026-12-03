g++ -c -o OGL.o OGL.cpp
g++ -o OGL OGL.o -l X11 -lGL -lGLEW -lSOIL
