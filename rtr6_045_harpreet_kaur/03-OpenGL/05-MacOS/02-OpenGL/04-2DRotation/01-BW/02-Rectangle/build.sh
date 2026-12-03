mkdir -p OGL.app/Contents/MacOS

clang -o OGL.app/Contents/MacOS/OGL OGL.m -framework Foundation -framework Cocoa -framework OpenGL -framework QuartzCore
