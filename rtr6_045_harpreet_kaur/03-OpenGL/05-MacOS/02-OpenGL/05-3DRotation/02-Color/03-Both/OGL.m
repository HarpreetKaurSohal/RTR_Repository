#import <Cocoa/Cocoa.h>           //like Windows.h
#import <Foundation/Foundation.h> //like stdio.h

// for graphics
#import "vmath.h"
#import <OpenGL/gl3.h> //in mac PP started when they had MacOS 3.x therefore 3
#import <OpenGL/gl3ext.h>
#import <QuartzCore/CVDisplayLink.h>

enum {
  AMC_ATTRIBUTE_POSITION = 0,
  AMC_ATTRIBUTE_COLOR,
  AMC_ATTRIBUTE_NORMAL,
  AMC_ATTRIBUTE_TEXCOORD
};

@class GLView; // forward declaration needed by the callback below

// global function declaration
CVReturn myDisplayLinkCallback(CVDisplayLinkRef displayLink,
                               const CVTimeStamp *now,
                               const CVTimeStamp *outputTime,
                               CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
                               void *displayLinkContext);

// Global variable
FILE *gpFile = nil;

@interface AppDelegate : NSObject <NSApplicationDelegate, NSWindowDelegate>
@end

@interface GLView : NSOpenGLView
- (CVReturn)getFrameForTime:(CVTimeStamp)time;
- (void)drawView;
@end

int main(int argc, const char *argv[]) {
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];

  NSApp = [NSApplication sharedApplication]; // here we create process

  [NSApp setDelegate:[[AppDelegate alloc] init]];
  [NSApp run];
  [pool release]; // drain can also be used i guess.
  return 0;
}

// now implement AppDelegate
// now using NSApplicationDelegate i will call something like WMCreate and
// WMDestroy in windowsOS

@implementation AppDelegate
// global
{
  NSWindow *window;
  GLView *glView;
}
- (void)applicationDidFinishLaunching:(NSNotification *)notification
// applicationDidFinishLaunching is coming from NSApplicationDelegate protocol
{
  // code
  // lets create a log file (NSBundle is Logical Representation of your
  // application directory)
  NSBundle *appBundle =
      [NSBundle mainBundle]; // special function (no alloc and init)
  NSString *appDirPath =
      [appBundle bundlePath]; // we will get path from root till window.app
  // therefore remove window.app from the path so the log file will we created
  // next to it not inside it.
  NSString *parentDirPath = [appDirPath stringByDeletingLastPathComponent];
  // NSString *logFilePath = [parentDirPath
  // stringByAppendingPathComponent:@"log.txt"   ];
  NSString *logFilePath =
      [NSString stringWithFormat:@"%@/log.txt",
                                 parentDirPath]; //%@ == providing absolute path
  // convert logFilePath
  const char *pszLogFileNameWithPath =
      [logFilePath cStringUsingEncoding:NSASCIIStringEncoding];

  // open log file
  gpFile = fopen(pszLogFileNameWithPath, "w");
  if (gpFile == nil) {
    // code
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
  // In the above function we have passed parameters using commas but in
  // objective c we use colons, spaces or new lines to pass parameters Then why
  // this works? : because NSMakeRect is a carbon API/function [carbon was
  // something before NS was launched, and carbon APIs are C APIs]
  window = [[NSWindow alloc]
      initWithContentRect:winRect
                styleMask:NSWindowStyleMaskTitled |
                          NSWindowStyleMaskMiniaturizable |
                          NSWindowStyleMaskClosable | NSWindowStyleMaskResizable
                  backing:NSBackingStoreBuffered
                    defer:NO]; // window created but show it immediately,
                               // therefore defer is NO, else it will be YES and
                               // it will not show the window

  // correction sent by Shraddha
  //  WithContentRect:winRect
  //  styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskMiniaturizable |
  //  NSWindowStyleMaskClosable | NSWindowStyleMaskResizable
  //  backing:NSBackingStoreBuffered

  // lets set window caption/title
  [window setTitle:@"RTR2024-045 Harpreet Kaur"];
  [window center];

  // In android we used create window over an Activity.
  // Activity we used to create inside onCreate method
  // and inside onCreate we used to create a View and then that view we used to
  // set as content view of the window. In objective c we will do the same.
  glView =
      [[GLView alloc] initWithFrame:winRect]; // want to create view as a global
                                              // object, therefore line 28.
  // initWithFrame is constructor
  [window setContentView:glView]; // set view as content view of the window.

  // In linux, closing a window does not mean destroying the window process.
  // Same here.
  // therefore don't forget to close/destroy the window process.
  // therefore we have NSWindowDelegate.
  [window setDelegate:self];          // self
  [window makeKeyAndOrderFront:self]; // we are making window as key window and
                                      // ordering it front.
  // key window means: it will be in focus.
}
- (void)applicationWillTerminate:(NSNotification *)notification
// applicationWillTerminate is coming from NSApplicationDelegate protocol
{
  // code
  // here we do things like closing gp file etc,etc
  //  [window close];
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

// Implementation of global callback function
CVReturn myDisplayLinkCallback(CVDisplayLinkRef displayLink,
                               const CVTimeStamp *now,
                               const CVTimeStamp *outputTime,
                               CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
                               void *displayLinkContext) {
  CVReturn result = [(GLView *)displayLinkContext getFrameForTime:*outputTime];
  return result;
}

@implementation GLView
// global variables
{
@private
  CVDisplayLinkRef displayLink;

  GLuint gVertexShaderObject;
  GLuint gFragmentShaderObject;
  GLuint gShaderProgramObject;

  GLuint gPyramidVao;
  GLuint gPyramidVbo_Position;
  GLuint gPyramidVbo_Color;
  GLuint gCubeVao;
  GLuint gCubeVbo_Position;
  GLuint gCubeVbo_Color;
  GLuint gMvpUniform;

  GLfloat gfAnglePyramid;
  GLfloat gfAngleCube;

  mat4 gPerspectiveProjectionMatrix;
}

// returns object's identity
- (id)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame]; // revise: eventBubbling
  if (self) {
    // code
    [[self window] setContentView:self]; // set view as content view of the
                                         // window. //similar to line 51
    // insted of using basic drawRect() to pain the background of the view we
    // will use a openGL complient way. because basic drawRect() is same a
    // WM_PAINT message in windowsOS. which we had to replace latern on with
    // openGL. glClearColor(); lets implement the openGL complient way of
    // drawRect().

    // NSOpenGL pixel format attributes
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
    // CG = core graphics

    // Create NSOpenGL pixel format
    NSOpenGLPixelFormat *pixelFormat = [[[NSOpenGLPixelFormat alloc]
        initWithAttributes:attributes] autorelease];
    if (pixelFormat == nil) {
      fprintf(gpFile, "Failed to create pixel format\n");
      [self uninitialize];
      [self release];
      [NSApp terminate:self];
    }

    NSOpenGLContext *glContext =
        [[[NSOpenGLContext alloc] initWithFormat:pixelFormat
                                    shareContext:nil] autorelease];
    if (glContext == nil) {
      fprintf(gpFile, "Failed to create openGL context\n");
      [self uninitialize];
      [self release];
      [NSApp terminate:self];
    }

    // set view's pixel format with our created pixel format
    [self setPixelFormat:pixelFormat];
    // set view's openGL context with our created openGL context
    [self setOpenGLContext:glContext];

    [self setWantsLayer:YES]; // set wantsLayer to YES to enable openGL because
                              // my os is above mavrick.
    NSColor *backgroundColor =
        [NSColor blackColor]; // blackColor is a special method which internally
                              // handles alloc and init.
    struct CGColor *bgColor =
        [backgroundColor CGColor]; // CGColor is a special method which
                                   // internally handles alloc and init.
    [[self layer] setBackgroundColor:bgColor];
  }
  return self;
}

- (CVReturn)getFrameForTime:(CVTimeStamp)time {
  // code
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
  [self drawView];
  [pool release];
  return kCVReturnSuccess;
}

- (void)drawView {
  [[self openGLContext] makeCurrentContext];
  CGLLockContext([[self openGLContext] CGLContextObj]);
  [self display];
  [self myUpdate];
  CGLFlushDrawable([[self openGLContext] CGLContextObj]);
  CGLUnlockContext([[self openGLContext] CGLContextObj]);
}

- (void)prepareOpenGL {
  // code
  [super prepareOpenGL];
  // make the openGL context the current context
  [[self openGLContext] makeCurrentContext];
  GLint swapInterval = 1;
  [[self openGLContext] setValues:&swapInterval
                     forParameter:NSOpenGLCPSwapInterval];
  [self initialize];

  // Create and start the display link
  CVDisplayLinkCreateWithActiveCGDisplays(&displayLink);
  CVDisplayLinkSetOutputCallback(displayLink, myDisplayLinkCallback,
                                 (__bridge void *)self);
  CGLContextObj cglContext = [[self openGLContext] CGLContextObj];
  CGLPixelFormatObj cglPixelFormat = [[self pixelFormat] CGLPixelFormatObj];
  CVDisplayLinkSetCurrentCGDisplayFromOpenGLContext(displayLink, cglContext,
                                                    cglPixelFormat);
  CVDisplayLinkStart(displayLink);
}

- (void)reshape {
  [super reshape];
  CGLLockContext([[self openGLContext] CGLContextObj]);

  NSRect rect = [self bounds];
  if (rect.size.height <= 0)
    rect.size.height = 1;

  [self resize:rect.size.width:rect.size.height];

  CGLUnlockContext([[self openGLContext] CGLContextObj]);
}

- (void)drawRect:(NSRect)dirtyRect {
  // code
  [self drawView];
}

// Currently window will take all the users event
// its our jon as developer to make our view respond to the users event.
// This is called as Responder Chain.
// Hey window please drop your respondership and give that to me.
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

- (int)initialize {
  // code
  [self printGLInfo];

  // Vertex Shader
  gVertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

  const GLchar *vertexShaderSourceCode =
      "#version 410 core"
      "\n"
      "in vec4 vPosition;"
      "in vec4 vColor;"
      "out vec4 out_color;"
      "uniform mat4 u_mvp_matrix;"
      "void main(void)"
      "{"
      "gl_Position = u_mvp_matrix * vPosition;"
      "out_color = vColor;"
      "}";

  glShaderSource(gVertexShaderObject, 1,
                 (const GLchar **)&vertexShaderSourceCode, NULL);
  glCompileShader(gVertexShaderObject);

  GLint iInfoLogLength = 0;
  GLint iShaderCompiledStatus = 0;
  char *szInfoLog = NULL;

  glGetShaderiv(gVertexShaderObject, GL_COMPILE_STATUS, &iShaderCompiledStatus);
  if (iShaderCompiledStatus == GL_FALSE) {
    glGetShaderiv(gVertexShaderObject, GL_INFO_LOG_LENGTH, &iInfoLogLength);
    if (iInfoLogLength > 0) {
      szInfoLog = (char *)malloc(iInfoLogLength);
      if (szInfoLog != NULL) {
        GLsizei written;
        glGetShaderInfoLog(gVertexShaderObject, iInfoLogLength, &written,
                           szInfoLog);
        fprintf(gpFile, "Vertex Shader Compilation Log : %s\n", szInfoLog);
        free(szInfoLog);
        [self release];
        [NSApp terminate:self];
      }
    }
  }

  // Fragment Shader
  gFragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

  const GLchar *fragmentShaderSourceCode = "#version 410 core"
                                           "\n"
                                           "in vec4 out_color;"
                                           "out vec4 fragColor;"
                                           "void main(void)"
                                           "{"
                                           "fragColor = out_color;"
                                           "}";

  glShaderSource(gFragmentShaderObject, 1,
                 (const GLchar **)&fragmentShaderSourceCode, NULL);
  glCompileShader(gFragmentShaderObject);

  iInfoLogLength = 0;
  iShaderCompiledStatus = 0;
  szInfoLog = NULL;

  glGetShaderiv(gFragmentShaderObject, GL_COMPILE_STATUS,
                &iShaderCompiledStatus);
  if (iShaderCompiledStatus == GL_FALSE) {
    glGetShaderiv(gFragmentShaderObject, GL_INFO_LOG_LENGTH, &iInfoLogLength);
    if (iInfoLogLength > 0) {
      szInfoLog = (char *)malloc(iInfoLogLength);
      if (szInfoLog != NULL) {
        GLsizei written;
        glGetShaderInfoLog(gFragmentShaderObject, iInfoLogLength, &written,
                           szInfoLog);
        fprintf(gpFile, "Fragment Shader Compilation Log : %s\n", szInfoLog);
        free(szInfoLog);
        [self release];
        [NSApp terminate:self];
      }
    }
  }

  // Shader Program
  gShaderProgramObject = glCreateProgram();
  glAttachShader(gShaderProgramObject, gVertexShaderObject);
  glAttachShader(gShaderProgramObject, gFragmentShaderObject);

  glBindAttribLocation(gShaderProgramObject, AMC_ATTRIBUTE_POSITION,
                       "vPosition");
  glBindAttribLocation(gShaderProgramObject, AMC_ATTRIBUTE_COLOR, "vColor");

  glLinkProgram(gShaderProgramObject);

  GLint iShaderProgramLinkStatus = 0;
  iInfoLogLength = 0;
  szInfoLog = NULL;

  glGetProgramiv(gShaderProgramObject, GL_LINK_STATUS,
                 &iShaderProgramLinkStatus);
  if (iShaderProgramLinkStatus == GL_FALSE) {
    glGetProgramiv(gShaderProgramObject, GL_INFO_LOG_LENGTH, &iInfoLogLength);
    if (iInfoLogLength > 0) {
      szInfoLog = (char *)malloc(iInfoLogLength);
      if (szInfoLog != NULL) {
        GLsizei written;
        glGetProgramInfoLog(gShaderProgramObject, iInfoLogLength, &written,
                            szInfoLog);
        fprintf(gpFile, "Shader Program Link Log : %s\n", szInfoLog);
        free(szInfoLog);
        [self release];
        [NSApp terminate:self];
      }
    }
  }

  gMvpUniform = glGetUniformLocation(gShaderProgramObject, "u_mvp_matrix");

  const GLfloat pyramidVertices[] = {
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

  const GLfloat pyramidColors[] = {
      // front
      1.0f, 0.0f, 0.0f, // red
      0.0f, 1.0f, 0.0f, // green
      0.0f, 0.0f, 1.0f, // blue

      // right
      1.0f, 0.0f, 0.0f, // red
      0.0f, 0.0f, 1.0f, // blue
      0.0f, 1.0f, 0.0f, // green

      // back
      1.0f, 0.0f, 0.0f, // red
      0.0f, 1.0f, 0.0f, // green
      0.0f, 0.0f, 1.0f, // blue

      // left
      1.0f, 0.0f, 0.0f, // red
      0.0f, 0.0f, 1.0f, // blue
      0.0f, 1.0f, 0.0f, // green
  };

  glGenVertexArrays(1, &gPyramidVao);
  glBindVertexArray(gPyramidVao);

  // Position VBO
  glGenBuffers(1, &gPyramidVbo_Position);
  glBindBuffer(GL_ARRAY_BUFFER, gPyramidVbo_Position);
  glBufferData(GL_ARRAY_BUFFER, sizeof(pyramidVertices), pyramidVertices,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // Color VBO
  glGenBuffers(1, &gPyramidVbo_Color);
  glBindBuffer(GL_ARRAY_BUFFER, gPyramidVbo_Color);
  glBufferData(GL_ARRAY_BUFFER, sizeof(pyramidColors), pyramidColors,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_COLOR, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_COLOR);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glBindVertexArray(0);

  const GLfloat cubeVertices[] = {
      // front
      1.0f, 1.0f, 1.0f,   // top-right of front
      -1.0f, 1.0f, 1.0f,  // top-left of front
      -1.0f, -1.0f, 1.0f, // bottom-left of front

      1.0f, 1.0f, 1.0f,   // top-right of front
      -1.0f, -1.0f, 1.0f, // bottom-left of front
      1.0f, -1.0f, 1.0f,  // bottom-right of front

      // right
      1.0f, 1.0f, -1.0f, // top-right of right
      1.0f, 1.0f, 1.0f,  // top-left of right
      1.0f, -1.0f, 1.0f, // bottom-left of right

      1.0f, 1.0f, -1.0f,  // top-right of right
      1.0f, -1.0f, 1.0f,  // bottom-left of right
      1.0f, -1.0f, -1.0f, // bottom-right of right

      // back
      1.0f, 1.0f, -1.0f,   // top-right of back
      -1.0f, 1.0f, -1.0f,  // top-left of back
      -1.0f, -1.0f, -1.0f, // bottom-left of back

      1.0f, 1.0f, -1.0f,   // top-right of back
      -1.0f, -1.0f, -1.0f, // bottom-left of back
      1.0f, -1.0f, -1.0f,  // bottom-right of back

      // left
      -1.0f, 1.0f, 1.0f,   // top-right of left
      -1.0f, 1.0f, -1.0f,  // top-left of left
      -1.0f, -1.0f, -1.0f, // bottom-left of left

      -1.0f, 1.0f, 1.0f,   // top-right of left
      -1.0f, -1.0f, -1.0f, // bottom-left of left
      -1.0f, -1.0f, 1.0f,  // bottom-right of left

      // top
      1.0f, 1.0f, -1.0f,  // top-right of top
      -1.0f, 1.0f, -1.0f, // top-left of top
      -1.0f, 1.0f, 1.0f,  // bottom-left of top

      1.0f, 1.0f, -1.0f, // top-right of top
      -1.0f, 1.0f, 1.0f, // bottom-left of top
      1.0f, 1.0f, 1.0f,  // bottom-right of top

      // bottom
      1.0f, -1.0f, 1.0f,   // top-right of bottom
      -1.0f, -1.0f, 1.0f,  // top-left of bottom
      -1.0f, -1.0f, -1.0f, // bottom-left of bottom

      1.0f, -1.0f, 1.0f,   // top-right of bottom
      -1.0f, -1.0f, -1.0f, // bottom-left of bottom
      1.0f, -1.0f, -1.0f,  // bottom-right of bottom
  };

  const GLfloat cubeColors[] = {
      // front (Red)
      1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
      1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
      // right (Green)
      0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
      0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f,
      // back (Blue)
      0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
      0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
      // left (Cyan)
      0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f,
      0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f,
      // top (Magenta)
      1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
      1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
      // bottom (Yellow)
      1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f,
      1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f};

  glGenVertexArrays(1, &gCubeVao);
  glBindVertexArray(gCubeVao);

  // Position VBO
  glGenBuffers(1, &gCubeVbo_Position);
  glBindBuffer(GL_ARRAY_BUFFER, gCubeVbo_Position);
  glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // Color VBO
  glGenBuffers(1, &gCubeVbo_Color);
  glBindBuffer(GL_ARRAY_BUFFER, gCubeVbo_Color);
  glBufferData(GL_ARRAY_BUFFER, sizeof(cubeColors), cubeColors, GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_COLOR, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_COLOR);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glBindVertexArray(0);

  glClearDepth(1.0f);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  mat4_perspective(gPerspectiveProjectionMatrix, 45.0f,
                   (GLfloat)800 / (GLfloat)600, 0.1f, 100.0f);

  gfAnglePyramid = 0.0f;
  gfAngleCube = 0.0f;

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

  mat4_perspective(gPerspectiveProjectionMatrix, 45.0f,
                   (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

- (void)display {
  // code
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glUseProgram(gShaderProgramObject);

  // Pyramid transformation
  mat4 modelViewMatrix;
  mat4 modelViewProjectionMatrix;
  mat4_identity(modelViewMatrix);
  mat4_identity(modelViewProjectionMatrix);

  mat4_translate(modelViewMatrix, -1.5f, 0.0f, -6.0f);

  mat4 rotationMatrix;
  mat4_rotateY(rotationMatrix, gfAnglePyramid);
  mat4_multiply(modelViewMatrix, modelViewMatrix, rotationMatrix);

  mat4_multiply(modelViewProjectionMatrix, gPerspectiveProjectionMatrix,
                modelViewMatrix);

  glUniformMatrix4fv(gMvpUniform, 1, GL_FALSE, modelViewProjectionMatrix);

  glBindVertexArray(gPyramidVao);
  glDrawArrays(GL_TRIANGLES, 0, 12);
  glBindVertexArray(0);

  // Cube transformation
  mat4_identity(modelViewMatrix);
  mat4_identity(modelViewProjectionMatrix);

  mat4_translate(modelViewMatrix, 1.5f, 0.0f, -7.0f);

  mat4_rotateX(rotationMatrix, gfAngleCube);
  mat4_multiply(modelViewMatrix, modelViewMatrix, rotationMatrix);
  mat4_rotateY(rotationMatrix, gfAngleCube);
  mat4_multiply(modelViewMatrix, modelViewMatrix, rotationMatrix);

  mat4_multiply(modelViewProjectionMatrix, gPerspectiveProjectionMatrix,
                modelViewMatrix);

  glUniformMatrix4fv(gMvpUniform, 1, GL_FALSE, modelViewProjectionMatrix);

  glBindVertexArray(gCubeVao);
  glDrawArrays(GL_TRIANGLES, 0, 36);
  glBindVertexArray(0);

  glUseProgram(0);
}

- (void)myUpdate {
  // code
  gfAnglePyramid = gfAnglePyramid + 1.0f;
  if (gfAnglePyramid >= 360.0f) {
    gfAnglePyramid = gfAnglePyramid - 360.0f;
  }

  gfAngleCube = gfAngleCube + 1.0f;
  if (gfAngleCube >= 360.0f) {
    gfAngleCube = gfAngleCube - 360.0f;
  }
}

- (void)uninitialize {
  // code
  if (gPyramidVao) {
    glDeleteVertexArrays(1, &gPyramidVao);
    gPyramidVao = 0;
  }

  if (gPyramidVbo_Position) {
    glDeleteBuffers(1, &gPyramidVbo_Position);
    gPyramidVbo_Position = 0;
  }

  if (gPyramidVbo_Color) {
    glDeleteBuffers(1, &gPyramidVbo_Color);
    gPyramidVbo_Color = 0;
  }

  if (gCubeVao) {
    glDeleteVertexArrays(1, &gCubeVao);
    gCubeVao = 0;
  }

  if (gCubeVbo_Position) {
    glDeleteBuffers(1, &gCubeVbo_Position);
    gCubeVbo_Position = 0;
  }

  if (gCubeVbo_Color) {
    glDeleteBuffers(1, &gCubeVbo_Color);
    gCubeVbo_Color = 0;
  }

  if (gShaderProgramObject) {
    glUseProgram(gShaderProgramObject);

    GLsizei shaderCount;
    GLuint *pShaders = NULL;
    glGetAttachedShaders(gShaderProgramObject, 0, &shaderCount, NULL);

    if (shaderCount > 0) {
      pShaders = (GLuint *)malloc(sizeof(GLuint) * shaderCount);
      if (pShaders) {
        glGetAttachedShaders(gShaderProgramObject, shaderCount, &shaderCount,
                             pShaders);

        for (GLsizei i = 0; i < shaderCount; i++) {
          glDetachShader(gShaderProgramObject, pShaders[i]);
          glDeleteShader(pShaders[i]);
          pShaders[i] = 0;
        }
        free(pShaders);
      }
    }

    glDeleteProgram(gShaderProgramObject);
    gShaderProgramObject = 0;
    glUseProgram(0);
  }
}

- (void)dealloc {
  // code
  //  [text release]; //NSString is a special variable, so event if its global
  //  we don't need to release it or alloc it while using it.
  [super dealloc];
}

@end
