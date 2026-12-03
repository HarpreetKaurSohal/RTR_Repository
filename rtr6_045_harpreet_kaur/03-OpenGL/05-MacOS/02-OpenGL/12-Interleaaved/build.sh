mkdir -p OGL.app/Contents/MacOS

clang -o OGL.app/Contents/MacOS/OGL OGL.mm -framework Foundation -framework Cocoa -framework OpenGL -framework QuartzCore
