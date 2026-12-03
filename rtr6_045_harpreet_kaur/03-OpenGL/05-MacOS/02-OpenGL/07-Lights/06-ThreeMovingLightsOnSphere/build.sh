mkdir -p OGL.app/Contents/MacOS

clang++ -DGL_SILENCE_DEPRECATION -o OGL.app/Contents/MacOS/OGL OGL.mm Sphere.mm -framework Foundation -framework Cocoa -framework OpenGL -framework QuartzCore


