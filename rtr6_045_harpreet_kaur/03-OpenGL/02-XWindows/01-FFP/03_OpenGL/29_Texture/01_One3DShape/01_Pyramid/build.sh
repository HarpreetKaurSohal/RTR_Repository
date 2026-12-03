gcc -c -o OGL.o OGL.c
gcc -o OGL OGL.o -l X11 -lGL -lGLU -lSOIL
