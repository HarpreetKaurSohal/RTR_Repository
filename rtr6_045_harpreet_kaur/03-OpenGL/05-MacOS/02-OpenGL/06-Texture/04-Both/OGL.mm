#import <Cocoa/Cocoa.h>           //like Windows.h
#import <Foundation/Foundation.h> //like stdio.h

// for graphics
#import "vmath.h"
#import <OpenGL/gl3.h> //in mac PP started when they had MacOS 3.x therefore 3
#import <OpenGL/gl3ext.h>
#import <QuartzCore/CVDisplayLink.h>

enum { AMC_ATTRIBUTE_POSITION = 0, AMC_ATTRIBUTE_TEXCOORD };

// global function declaration
#ifdef __cplusplus
extern "C" {
#endif
CVReturn myDisplayLinkCallback(CVDisplayLinkRef, const CVTimeStamp *,
                               const CVTimeStamp *, CVOptionFlags,
                               CVOptionFlags *, void *);
#ifdef __cplusplus
}
#endif

// Global variable
FILE *gpFile = nil;

@interface AppDelegate : NSObject <NSApplicationDelegate, NSWindowDelegate>
@end

@interface GLView : NSOpenGLView
- (void)uninitialize;
- (CVReturn)getFrameForTime:(const CVTimeStamp *)outputTime;
@end

int main(int argc, const char *argv[]) {
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];

  NSApp = [NSApplication sharedApplication]; // here we create process

  [NSApp setDelegate:[[AppDelegate alloc] init]];

  [NSApp run];

  [pool release];

  return 0;
}

@implementation AppDelegate
// field variable declaration block
{
  NSWindow *window;
  GLView *glView;
}
- (void)applicationDidFinishLaunching:(NSNotification *)notification {
  // code
  // create a log file
  NSBundle *appBundle = [NSBundle mainBundle];
  NSString *appDirPath = [appBundle bundlePath];
  NSString *parentDirPath = [appDirPath stringByDeletingLastPathComponent];
  NSString *logFilePath =
      [NSString stringWithFormat:@"%@/log.txt", parentDirPath];
  const char *pszLogFileNameWithPath =
      [logFilePath cStringUsingEncoding:NSASCIIStringEncoding];

  gpFile = fopen(pszLogFileNameWithPath, "w");
  if (gpFile == nil) {
    // message box
    NSAlert *alert = [[NSAlert alloc] init];
    [alert setAlertStyle:NSAlertStyleCritical]; // informational, warning,
                                                // critical.
    [alert setMessageText:@"Failed to create log file"];
    [alert addButtonWithTitle:@"Exit"];
    [alert runModal]; // modal means user will have to react with it before the
                      // program can continue.
    // modeless means user can interact with he app event after not reacting to
    // the message box.

    [alert release];

    [self release];
    [NSApp terminate:self];
  } else {
    fprintf(gpFile, "Program started successfully\n");
  }

  NSRect winRect = NSMakeRect(0.0, 0.0, 800.0, 600.0); // x,y,width,height
  window = [[NSWindow alloc]
      initWithContentRect:winRect
                styleMask:NSWindowStyleMaskTitled |
                          NSWindowStyleMaskMiniaturizable |
                          NSWindowStyleMaskClosable | NSWindowStyleMaskResizable
                  backing:NSBackingStoreBuffered
                    defer:NO];

  [window setTitle:@"RTR2024-045 Harpreet Kaur"];
  [window center];

  glView = [[GLView alloc] initWithFrame:winRect];
  [window setContentView:glView];
  [window setDelegate:self];
  [window makeKeyAndOrderFront:self];
}

- (void)applicationWillTerminate:(NSNotification *)notification {
  // code
  // here we do things like closing gp file etc,etc
  if (gpFile) {
    fprintf(gpFile, "Program terminated successfully\n");
    fclose(gpFile);
    gpFile = NULL;
  }
}

// This function/message windowWillClose is coming from NSWindowDelegate
// protocol
- (void)windowWillClose:(NSNotification *)notification {
  // code
  // here we actually kill the application and not only just he window
  [NSApp terminate:self];
}

// This function is from NSObject protocol
- (void)dealloc {
  // code
  [glView release];
  [window release];
  [super dealloc];
}

@end

#ifdef __cplusplus
extern "C" {
#endif
CVReturn myDisplayLinkCallback(CVDisplayLinkRef displayLink,
                               const CVTimeStamp *now,
                               const CVTimeStamp *outputTime,
                               CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
                               void *displayLinkContext) {
  return [(GLView *)displayLinkContext getFrameForTime:outputTime];
}
#ifdef __cplusplus
}
#endif

@implementation GLView
// global variables
{
@private
  CVDisplayLinkRef displayLink;

  GLuint shaderProgramObject;

  // Pyramid resources
  GLuint vao_pyramid;
  GLuint vbo_position_pyramid;
  GLuint vbo_texcoord_pyramid;

  // Cube resources
  GLuint vao_cube;
  GLuint vbo_position_cube;
  GLuint vbo_texcoord_cube;

  GLuint mvpMatrixUniform;

  mat4 perspectiveProjectionMatrix;

  // Rotation angles
  GLfloat anglePyramid;
  GLfloat angleCube;

  // Texture variables
  GLuint textureStone;
  GLuint textureKundali;
  GLuint textureSamplerUniform;
}

- (id)initWithFrame:(NSRect)frame {
  // code
  self = [super initWithFrame:frame];

  if (self) {
    [[self window] setContentView:self];

    // NSopengl pixel format attributes
    NSOpenGLPixelFormatAttribute attributes[] = {
        NSOpenGLPFAOpenGLProfile,
        NSOpenGLProfileVersion4_1Core,
        NSOpenGLPFAScreenMask,
        CGDisplayIDToOpenGLDisplayMask(kCGDirectMainDisplay),
        NSOpenGLPFANoRecovery,
        NSOpenGLPFAAccelerated,
        NSOpenGLPFAColorSize,
        24,
        NSOpenGLPFADepthSize,
        24,
        NSOpenGLPFAAlphaSize,
        8,
        NSOpenGLPFADoubleBuffer,
        0};

    // create ns opengl pixel format
    NSOpenGLPixelFormat *pixelFormat = [[[NSOpenGLPixelFormat alloc]
        initWithAttributes:attributes] autorelease];
    if (pixelFormat == nil) {
      fprintf(gpFile, "NSOpenGLPixelFormat cannot be created..\n");
      [self uninitialize];
      [self release];
      [NSApp terminate:self];
    }

    // create NSOpenGL context
    NSOpenGLContext *glContext =
        [[[NSOpenGLContext alloc] initWithFormat:pixelFormat
                                    shareContext:nil] autorelease];
    if (glContext == nil) {
      fprintf(gpFile, "NSOpenGLContext cannot be created..\n");
      [self uninitialize];
      [self release];
      [NSApp terminate:self];
    }

    // set view PixelFormat with our created format
    [self setPixelFormat:pixelFormat];

    // set view openglcontext with our context
    [self setOpenGLContext:glContext];

    [self setWantsLayer:YES];
    [[self layer] setBackgroundColor:[[NSColor blackColor] CGColor]];
  }

  return (self);
}

- (CVReturn)getFrameForTime:(const CVTimeStamp *)outputTime {
  // code
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
  [self drawView];
  [pool release];

  return (kCVReturnSuccess);
}

- (void)prepareOpenGL {
  // code
  [super prepareOpenGL];

  // make the opengl context as current context
  [[self openGLContext] makeCurrentContext];

  // set swap interval to 1 to synchronize arrival of buffer in couble buffering
  // without screen tearing
  GLint swapInterval = 1;
  [[self openGLContext] setValues:&swapInterval
                     forParameter:NSOpenGLCPSwapInterval];

  // now call our initialize here
  [self initialize];

  // start the display link to create the separate rendering thread
  // create the display link
  CVDisplayLinkCreateWithActiveCGDisplays(&displayLink);
  // set the callback function of this displylink
  CVDisplayLinkSetOutputCallback(displayLink, &myDisplayLinkCallback,
                                 (__bridge void *)self);
  // convert NS pixel format to CGl pixel format
  CGLPixelFormatObj cglPixelFormat = [[self pixelFormat] CGLPixelFormatObj];
  // convert NS opengl format to CGl opengl format
  CGLContextObj cglContext = [[self openGLContext] CGLContextObj];
  // set above cgl pixel format and cgl context as current displays cgl context
  // and cgl pixel format for this display link
  CVDisplayLinkSetCurrentCGDisplayFromOpenGLContext(displayLink, cglContext,
                                                    cglPixelFormat);
  // start the display link
  CVDisplayLinkStart(displayLink);
}

- (void)reshape {
  // code
  [super reshape];
  [[self openGLContext] makeCurrentContext];
  CGLLockContext([[self openGLContext] CGLContextObj]);

  NSRect viewRect = [self bounds];
  int width = (int)viewRect.size.width;
  int height = (int)viewRect.size.height;
  [self resize:width:height];
  CGLUnlockContext([[self openGLContext] CGLContextObj]);
}

- (void)drawView {
  // code
  [[self openGLContext] makeCurrentContext];
  CGLLockContext([[self openGLContext] CGLContextObj]);
  [self display];
  [self myUpdate];
  // double buffer = swapBuffers
  CGLFlushDrawable([[self openGLContext] CGLContextObj]);

  CGLUnlockContext([[self openGLContext] CGLContextObj]);
}

- (void)drawRect:(NSRect)dirtyRect {
  // code
  // to avoid flickering
  [self drawView];
}

- (BOOL)acceptsFirstResponder {
  // code
  [[self window] makeFirstResponder:self];

  return YES;
}

- (void)keyDown:(NSEvent *)event {
  // code
  int key = (int)[[event characters] characterAtIndex:0];

  switch (key) {
  case 27:
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
    break;
  case 'F':
  case 'f':
    [[self window] toggleFullScreen:self];
    break;
  default:
    break;
  }
}

- (void)mouseDown:(NSEvent *)event {
  // code
}

- (GLuint)loadGLTexture:(const char *)textureFileName {
  // code
  NSBundle *appBundle = [NSBundle mainBundle];
  NSString *appDirPath = [appBundle bundlePath];
  NSString *parentDirPath = [appDirPath stringByDeletingLastPathComponent];
  // get full texture file path as NSstring
  NSString *textureFileNameWithPath =
      [NSString stringWithFormat:@"%@/%s", parentDirPath, textureFileName];
  // get NS image of our texture file
  NSImage *nsImage =
      [[NSImage alloc] initWithContentsOfFile:textureFileNameWithPath];
  if (!nsImage)
    return 0;

  // convert NSImage to CGImage
  CGImageRef cgImage = [nsImage CGImageForProposedRect:nil
                                               context:nil
                                                 hints:nil];
  // get width of image
  int imageWidth = (int)CGImageGetWidth(cgImage);
  // get height of image
  int imageHeight = (int)CGImageGetHeight(cgImage);
  // for image data
  // 1: get CGDataProvider
  CGDataProviderRef CGDataProvider = CGImageGetDataProvider(cgImage);
  // 2: get CGDataRepresentation of CGData
  CFDataRef cfData = CGDataProviderCopyData(CGDataProvider);
  // 3: get CFData in form of bytes
  void *imageData = (void *)CFDataGetBytePtr(cfData);

  // Generate OpenGl texture object
  GLuint texture;
  glGenTextures(1, &texture);

  // bind to the newly created empty structure object
  glBindTexture(GL_TEXTURE_2D, texture);

  // unpack the image in memory for faster loading
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

  // mipmapping functions
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, imageWidth, imageHeight, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, imageData);
  glGenerateMipmap(GL_TEXTURE_2D);

  glBindTexture(GL_TEXTURE_2D, 0);
  CFRelease(cfData);
  [nsImage release];
  return texture;
}

- (int)initialize {
  // code
  [self printGLInfo];

  // Vertex Shader
  GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

  const GLchar *vertexShaderSourceCode =
      "#version 410 core"
      "\n"
      "in vec4 vPosition;\n"
      "in vec2 vTexCoord;\n"
      "out vec2 out_texcoord;\n"
      "uniform mat4 u_mvp_matrix;\n"
      "void main(void) {\n"
      "gl_Position = u_mvp_matrix * vPosition;\n"
      "out_texcoord = vTexCoord;\n"
      "}\n";

  glShaderSource(vertexShaderObject, 1,
                 (const GLchar **)&vertexShaderSourceCode, NULL);
  glCompileShader(vertexShaderObject);

  GLint iInfoLogLength = 0;
  GLint iShaderCompiledStatus = 0;
  char *szInfoLog = NULL;

  glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &iShaderCompiledStatus);
  if (iShaderCompiledStatus == GL_FALSE) {
    glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &iInfoLogLength);
    if (iInfoLogLength > 0) {
      szInfoLog = (char *)malloc(iInfoLogLength);
      if (szInfoLog != NULL) {
        GLsizei written;
        glGetShaderInfoLog(vertexShaderObject, iInfoLogLength, &written,
                           szInfoLog);
        fprintf(gpFile, "Vertex Shader Compilation Log : %s\n", szInfoLog);
        free(szInfoLog);
        [self release];
        [self uninitialize];
        [NSApp terminate:self];
      }
    }
  }

  // Fragment Shader
  GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

  const GLchar *fragmentShaderSourceCode =
      "#version 410 core"
      "\n"
      "in vec2 out_texcoord;\n"
      "uniform sampler2D u_texture0;\n"
      "out vec4 fragColor;\n"
      "void main(void) \n"
      "{\n"
      "fragColor = texture(u_texture0, out_texcoord);\n"
      "}\n";

  glShaderSource(fragmentShaderObject, 1,
                 (const GLchar **)&fragmentShaderSourceCode, NULL);
  glCompileShader(fragmentShaderObject);

  iInfoLogLength = 0;
  iShaderCompiledStatus = 0;
  szInfoLog = NULL;

  glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS,
                &iShaderCompiledStatus);
  if (iShaderCompiledStatus == GL_FALSE) {
    glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &iInfoLogLength);
    if (iInfoLogLength > 0) {
      szInfoLog = (char *)malloc(iInfoLogLength);
      if (szInfoLog != NULL) {
        GLsizei written;
        glGetShaderInfoLog(fragmentShaderObject, iInfoLogLength, &written,
                           szInfoLog);
        fprintf(gpFile, "Fragment Shader Compilation Log : %s\n", szInfoLog);
        free(szInfoLog);
        [self release];
        [self uninitialize];
        [NSApp terminate:self];
      }
    }
  }

  // Shader Program
  shaderProgramObject = glCreateProgram();
  glAttachShader(shaderProgramObject, vertexShaderObject);
  glAttachShader(shaderProgramObject, fragmentShaderObject);

  glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION,
                       "vPosition");
  glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_TEXCOORD,
                       "vTexCoord");

  glLinkProgram(shaderProgramObject);

  GLint iShaderProgramLinkStatus = 0;
  iInfoLogLength = 0;
  szInfoLog = NULL;

  glGetProgramiv(shaderProgramObject, GL_LINK_STATUS,
                 &iShaderProgramLinkStatus);
  if (iShaderProgramLinkStatus == GL_FALSE) {
    glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &iInfoLogLength);
    if (iInfoLogLength > 0) {
      szInfoLog = (char *)malloc(iInfoLogLength);
      if (szInfoLog != NULL) {
        GLsizei written;
        glGetProgramInfoLog(shaderProgramObject, iInfoLogLength, &written,
                            szInfoLog);
        fprintf(gpFile, "Shader Program Link Log : %s\n", szInfoLog);
        free(szInfoLog);
        [self release];
        [self uninitialize];
        [NSApp terminate:self];
      }
    }
  }

  mvpMatrixUniform = glGetUniformLocation(shaderProgramObject, "u_mvp_matrix");
  textureSamplerUniform =
      glGetUniformLocation(shaderProgramObject, "u_texture0");

  // --- Pyramid Data ---
  const GLfloat pyramid_position[] = {
      // front
      0.0f, 1.0f, 0.0f,   // front-top
      -1.0f, -1.0f, 1.0f, // front-left
      1.0f, -1.0f, 1.0f,  // front-right

      // right
      0.0f, 1.0f, 0.0f,   // right-top
      1.0f, -1.0f, 1.0f,  // right-left
      1.0f, -1.0f, -1.0f, // right-right

      // back
      0.0f, 1.0f, 0.0f,    // back-top
      1.0f, -1.0f, -1.0f,  // back-left
      -1.0f, -1.0f, -1.0f, // back-right

      // left
      0.0f, 1.0f, 0.0f,    // left-top
      -1.0f, -1.0f, -1.0f, // left-left
      -1.0f, -1.0f, 1.0f,  // left-right
  };

  const GLfloat pyramid_texcoord[] = {
      // front
      0.5f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,

      // right
      0.5f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      0.0f,

      // back
      0.5f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,

      // left
      0.5f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      0.0f,
  };

  // PYRAMID VAO
  glGenVertexArrays(1, &vao_pyramid);
  glBindVertexArray(vao_pyramid);

  glGenBuffers(1, &vbo_position_pyramid);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_position_pyramid);
  glBufferData(GL_ARRAY_BUFFER, sizeof(pyramid_position), pyramid_position,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glGenBuffers(1, &vbo_texcoord_pyramid);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_texcoord_pyramid);
  glBufferData(GL_ARRAY_BUFFER, sizeof(pyramid_texcoord), pyramid_texcoord,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glBindVertexArray(0);

  // --- Cube Data ---
  const GLfloat cube_position[] = {
      // front
      1.0f,
      1.0f,
      1.0f,
      -1.0f,
      1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      1.0f,
      1.0f,
      1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      1.0f,
      1.0f,
      -1.0f,
      1.0f,

      // right
      1.0f,
      1.0f,
      -1.0f,
      1.0f,
      1.0f,
      1.0f,
      1.0f,
      -1.0f,
      1.0f,
      1.0f,
      1.0f,
      -1.0f,
      1.0f,
      -1.0f,
      1.0f,
      1.0f,
      -1.0f,
      -1.0f,

      // back
      -1.0f,
      1.0f,
      -1.0f,
      1.0f,
      1.0f,
      -1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      -1.0f,
      1.0f,
      -1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      -1.0f,
      -1.0f,
      -1.0f,

      // left
      -1.0f,
      1.0f,
      1.0f,
      -1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      -1.0f,
      -1.0f,
      -1.0f,
      1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      -1.0f,
      -1.0f,
      -1.0f,
      1.0f,

      // top
      1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      1.0f,
      1.0f,
      1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      1.0f,
      1.0f,
      1.0f,
      1.0f,
      1.0f,

      // bottom
      1.0f,
      -1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      -1.0f,
      1.0f,
      -1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      -1.0f,
      1.0f,
      -1.0f,
      -1.0f,
  };

  const GLfloat cube_texcoord[] = {
      // front
      1.0f,
      1.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      // right
      1.0f,
      1.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      // back
      1.0f,
      1.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      // left
      1.0f,
      1.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      // top
      1.0f,
      1.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      // bottom
      1.0f,
      1.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
  };

  // CUBE VAO
  glGenVertexArrays(1, &vao_cube);
  glBindVertexArray(vao_cube);

  glGenBuffers(1, &vbo_position_cube);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_position_cube);
  glBufferData(GL_ARRAY_BUFFER, sizeof(cube_position), cube_position,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glGenBuffers(1, &vbo_texcoord_cube);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_texcoord_cube);
  glBufferData(GL_ARRAY_BUFFER, sizeof(cube_texcoord), cube_texcoord,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glBindVertexArray(0);

  // depth related function calls
  glClearDepth(1.0f);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

  textureStone = [self loadGLTexture:"Stone.bmp"];
  textureKundali = [self loadGLTexture:"Kundali.bmp"];

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  mat4_identity(perspectiveProjectionMatrix);

  return 0;
}

- (void)printGLInfo {
  // code
  fprintf(gpFile, "OpenGL Info\n");
  fprintf(gpFile, "OpenGL Vendor: %s\n", glGetString(GL_VENDOR));
  fprintf(gpFile, "OpenGL Renderer: %s\n", glGetString(GL_RENDERER));
  fprintf(gpFile, "OpenGL Version: %s\n", glGetString(GL_VERSION));
  fprintf(gpFile, "OpenGL Shading Language Version: %s\n",
          glGetString(GL_SHADING_LANGUAGE_VERSION));
}

- (void)resize:(int)width:(int)height {
  // code
  if (height == 0)
    height = 1;
  glViewport(0, 0, (GLsizei)width, (GLsizei)height);

  // perspective projection
  mat4_perspective(perspectiveProjectionMatrix, 45.0f,
                   (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

- (void)display {
  // code
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glUseProgram(shaderProgramObject);

  mat4 modelViewMatrix;
  mat4 rotationMatrix;
  mat4 modelViewProjectionMatrix;

  // --- Draw Pyramid ---
  mat4_identity(modelViewMatrix);
  mat4_identity(rotationMatrix);
  mat4_identity(modelViewProjectionMatrix);

  mat4_translate(modelViewMatrix, -1.5f, 0.0f, -6.0f);
  mat4_rotateY(rotationMatrix, anglePyramid);
  mat4_multiply(modelViewMatrix, modelViewMatrix, rotationMatrix);
  mat4_multiply(modelViewProjectionMatrix, perspectiveProjectionMatrix,
                modelViewMatrix);

  glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, textureStone);
  glUniform1i(textureSamplerUniform, 0);

  glBindVertexArray(vao_pyramid);
  glDrawArrays(GL_TRIANGLES, 0, 12);
  glBindVertexArray(0);

  // --- Draw Cube ---
  mat4_identity(modelViewMatrix);
  mat4_identity(rotationMatrix);
  mat4_identity(modelViewProjectionMatrix);

  mat4_translate(modelViewMatrix, 1.5f, 0.0f, -6.0f);

  mat4 rotationMatrixX, rotationMatrixY, rotationMatrixZ;
  mat4_rotateX(rotationMatrixX, angleCube);
  mat4_rotateY(rotationMatrixY, angleCube);
  mat4_rotateX(rotationMatrixZ, angleCube);

  mat4_multiply(rotationMatrix, rotationMatrixX, rotationMatrixY);
  mat4_multiply(rotationMatrix, rotationMatrix, rotationMatrixZ);
  mat4_multiply(modelViewMatrix, modelViewMatrix, rotationMatrix);
  mat4_multiply(modelViewProjectionMatrix, perspectiveProjectionMatrix,
                modelViewMatrix);

  glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, textureKundali);
  glUniform1i(textureSamplerUniform, 0);

  glBindVertexArray(vao_cube);
  glDrawArrays(GL_TRIANGLES, 0, 36);
  glBindVertexArray(0);

  glUseProgram(0);
}

- (void)myUpdate {
  // code
  anglePyramid += 1.0f;
  if (anglePyramid >= 360.0f)
    anglePyramid -= 360.0f;

  angleCube += 1.0f;
  if (angleCube >= 360.0f)
    angleCube -= 360.0f;
}

- (void)uninitialize {
  // code
  if (vao_pyramid)
    glDeleteVertexArrays(1, &vao_pyramid);
  if (vbo_position_pyramid)
    glDeleteBuffers(1, &vbo_position_pyramid);
  if (vbo_texcoord_pyramid)
    glDeleteBuffers(1, &vbo_texcoord_pyramid);

  if (vao_cube)
    glDeleteVertexArrays(1, &vao_cube);
  if (vbo_position_cube)
    glDeleteBuffers(1, &vbo_position_cube);
  if (vbo_texcoord_cube)
    glDeleteBuffers(1, &vbo_texcoord_cube);

  if (textureStone)
    glDeleteTextures(1, &textureStone);
  if (textureKundali)
    glDeleteTextures(1, &textureKundali);

  if (shaderProgramObject) {
    glUseProgram(shaderProgramObject);
    GLsizei shaderCount;
    GLuint *pShaders = NULL;
    glGetAttachedShaders(shaderProgramObject, 0, &shaderCount, NULL);
    if (shaderCount > 0) {
      pShaders = (GLuint *)malloc(sizeof(GLuint) * shaderCount);
      if (pShaders) {
        glGetAttachedShaders(shaderProgramObject, shaderCount, &shaderCount,
                             pShaders);
        for (GLsizei i = 0; i < shaderCount; i++) {
          glDetachShader(shaderProgramObject, pShaders[i]);
          glDeleteShader(pShaders[i]);
        }
        free(pShaders);
      }
    }
    glDeleteProgram(shaderProgramObject);
    shaderProgramObject = 0;
    glUseProgram(0);
  }
}

@end
