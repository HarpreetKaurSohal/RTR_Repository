#import "vmath.h"
#import <Cocoa/Cocoa.h>
#import <Foundation/Foundation.h>
#import <OpenGL/gl3.h>
#import <OpenGL/gl3ext.h>
#import <QuartzCore/CVDisplayLink.h>

enum {
  AMC_ATTRIBUTE_POSITION = 0,
};

@class GLView;

#ifdef __cplusplus
extern "C" {
#endif
CVReturn myDisplayLinkCallback(CVDisplayLinkRef displayLink,
                               const CVTimeStamp *now,
                               const CVTimeStamp *outputTime,
                               CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
                               void *displayLinkContext);
#ifdef __cplusplus
}
#endif

FILE *gpFile = NULL;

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

@implementation GLView {
@private
  CVDisplayLinkRef displayLink;

  GLuint vertexShaderObject;
  GLuint tessellationControlShaderObject;
  GLuint tessellationEvaluationShaderObject;
  GLuint fragmentShaderObject;
  GLuint shaderProgramObject;

  GLuint vao;
  GLuint vbo_position;

  GLuint mvpMatrixUniform;
  GLuint numberOfLineSegmentsUniform;
  GLuint numberOfLineStripsUniform;
  GLuint lineColorUniform;

  unsigned int uiNumberOfLineSegment;
  mat4 perspectiveProjectionMatrix;
}

- (id)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    [[self window] setContentView:self];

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

    [self setPixelFormat:pixelFormat];
    [self setOpenGLContext:glContext];

    [self setWantsLayer:YES];
    [[self layer] setBackgroundColor:[[NSColor blackColor] CGColor]];
  }
  return self;
}

- (CVReturn)getFrameForTime:(const CVTimeStamp *)outputTime {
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
  [super prepareOpenGL];
  [[self openGLContext] makeCurrentContext];
  GLint swapInterval = 1;
  [[self openGLContext] setValues:&swapInterval
                     forParameter:NSOpenGLCPSwapInterval];
  [self initialize];

  CVDisplayLinkCreateWithActiveCGDisplays(&displayLink);
  CVDisplayLinkSetOutputCallback(displayLink, &myDisplayLinkCallback,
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
  [self drawView];
}

- (BOOL)acceptsFirstResponder {
  [[self window] makeFirstResponder:self];
  return YES;
}

- (void)keyDown:(NSEvent *)event {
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
  case NSUpArrowFunctionKey:
    uiNumberOfLineSegment++;
    if (uiNumberOfLineSegment > 30) {
      uiNumberOfLineSegment = 30;
    }
    break;
  case NSDownArrowFunctionKey:
    uiNumberOfLineSegment--;
    if (uiNumberOfLineSegment <= 0) {
      uiNumberOfLineSegment = 1;
    }
    break;
  default:
    break;
  }
}

- (void)mouseDown:(NSEvent *)event {
}

- (int)initialize {
  [self printGLInfo];

  uiNumberOfLineSegment = 1;

  vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
  const GLchar *vertexShaderSourceCode =
      "#version 410 core\n"
      "in vec2 aPosition;\n"
      "void main(void) {\n"
      "gl_Position = vec4(aPosition,0.0,1.0);\n"
      "}\n";
  glShaderSource(vertexShaderObject, 1,
                 (const GLchar **)&vertexShaderSourceCode, NULL);
  glCompileShader(vertexShaderObject);

  GLint status;
  glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    GLint infoLogLength = 0;
    glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
    if (infoLogLength > 0) {
      char *szInfoLog = (char *)malloc(infoLogLength);
      glGetShaderInfoLog(vertexShaderObject, infoLogLength, NULL, szInfoLog);
      fprintf(gpFile, "Vertex Shader log : %s\n", szInfoLog);
      free(szInfoLog);
    }
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }

  tessellationControlShaderObject = glCreateShader(GL_TESS_CONTROL_SHADER);
  const GLchar *tcsSourceCode =
      "#version 410 core\n"
      "layout(vertices=4)out;\n"
      "uniform int uNumberOfLineSegments;\n"
      "uniform int uNumberOfLineStrips;\n"
      "void main(void) {\n"
      "gl_out[gl_InvocationID].gl_Position = "
      "gl_in[gl_InvocationID].gl_Position;\n"
      "gl_TessLevelOuter[0]=float(uNumberOfLineStrips);\n"
      "gl_TessLevelOuter[1]=float(uNumberOfLineSegments);\n"
      "}\n";
  glShaderSource(tessellationControlShaderObject, 1, &tcsSourceCode, NULL);
  glCompileShader(tessellationControlShaderObject);
  glGetShaderiv(tessellationControlShaderObject, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    GLint infoLogLength = 0;
    glGetShaderiv(tessellationControlShaderObject, GL_INFO_LOG_LENGTH,
                  &infoLogLength);
    if (infoLogLength > 0) {
      char *szInfoLog = (char *)malloc(infoLogLength);
      glGetShaderInfoLog(tessellationControlShaderObject, infoLogLength, NULL,
                         szInfoLog);
      fprintf(gpFile, "TCS log : %s\n", szInfoLog);
      free(szInfoLog);
    }
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }

  tessellationEvaluationShaderObject =
      glCreateShader(GL_TESS_EVALUATION_SHADER);
  const GLchar *tesSourceCode =
      "#version 410 core\n"
      "layout(isolines)in;\n"
      "uniform mat4 uMvpMatrix;\n"
      "void main(void) {\n"
      "vec3 p0 = gl_in[0].gl_Position.xyz;\n"
      "vec3 p1 = gl_in[1].gl_Position.xyz;\n"
      "vec3 p2 = gl_in[2].gl_Position.xyz;\n"
      "vec3 p3 = gl_in[3].gl_Position.xyz;\n"
      "vec3 p = p0 * (1.0 - gl_TessCoord.x) * (1.0 - gl_TessCoord.x) * (1.0 - "
      "gl_TessCoord.x) + p1 * 3.0 * gl_TessCoord.x * (1.0 - gl_TessCoord.x) * "
      "(1.0 - gl_TessCoord.x) + p2 * 3.0  * gl_TessCoord.x  * gl_TessCoord.x * "
      "(1.0 - gl_TessCoord.x) + p3 * gl_TessCoord.x * gl_TessCoord.x * "
      "gl_TessCoord.x;\n"
      "gl_Position = uMvpMatrix * vec4(p,1.0);\n"
      "}\n";
  glShaderSource(tessellationEvaluationShaderObject, 1, &tesSourceCode, NULL);
  glCompileShader(tessellationEvaluationShaderObject);
  glGetShaderiv(tessellationEvaluationShaderObject, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    GLint infoLogLength = 0;
    glGetShaderiv(tessellationEvaluationShaderObject, GL_INFO_LOG_LENGTH,
                  &infoLogLength);
    if (infoLogLength > 0) {
      char *szInfoLog = (char *)malloc(infoLogLength);
      glGetShaderInfoLog(tessellationEvaluationShaderObject, infoLogLength,
                         NULL, szInfoLog);
      fprintf(gpFile, "TES log : %s\n", szInfoLog);
      free(szInfoLog);
    }
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }

  fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
  const GLchar *fragmentShaderSourceCode = "#version 410 core\n"
                                           "uniform vec4 uLineColor;\n"
                                           "out vec4 FragColor;\n"
                                           "void main(void) {\n"
                                           "FragColor = uLineColor;\n"
                                           "}\n";
  glShaderSource(fragmentShaderObject, 1,
                 (const GLchar **)&fragmentShaderSourceCode, NULL);
  glCompileShader(fragmentShaderObject);
  glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    GLint infoLogLength = 0;
    glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
    if (infoLogLength > 0) {
      char *szInfoLog = (char *)malloc(infoLogLength);
      glGetShaderInfoLog(fragmentShaderObject, infoLogLength, NULL, szInfoLog);
      fprintf(gpFile, "FS log : %s\n", szInfoLog);
      free(szInfoLog);
    }
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }

  shaderProgramObject = glCreateProgram();
  glAttachShader(shaderProgramObject, vertexShaderObject);
  glAttachShader(shaderProgramObject, tessellationControlShaderObject);
  glAttachShader(shaderProgramObject, tessellationEvaluationShaderObject);
  glAttachShader(shaderProgramObject, fragmentShaderObject);
  glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION,
                       "aPosition");
  glLinkProgram(shaderProgramObject);

  glGetProgramiv(shaderProgramObject, GL_LINK_STATUS, &status);
  if (status == GL_FALSE) {
    GLint infoLogLength = 0;
    glGetProgramiv(shaderProgramObject, GL_INFO_LOG_LENGTH, &infoLogLength);
    if (infoLogLength > 0) {
      char *szInfoLog = (char *)malloc(infoLogLength);
      glGetProgramInfoLog(shaderProgramObject, infoLogLength, NULL, szInfoLog);
      fprintf(gpFile, "Program log : %s\n", szInfoLog);
      free(szInfoLog);
    }
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }

  mvpMatrixUniform = glGetUniformLocation(shaderProgramObject, "uMvpMatrix");
  numberOfLineSegmentsUniform =
      glGetUniformLocation(shaderProgramObject, "uNumberOfLineSegments");
  numberOfLineStripsUniform =
      glGetUniformLocation(shaderProgramObject, "uNumberOfLineStrips");
  lineColorUniform = glGetUniformLocation(shaderProgramObject, "uLineColor");

  const GLfloat line_position[] = {-1.0f, -1.0f, -0.5f, 1.0f,
                                   0.5f,  -1.0f, 1.0f,  1.0f};

  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  glGenBuffers(1, &vbo_position);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_position);
  glBufferData(GL_ARRAY_BUFFER, sizeof(line_position), line_position,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 2, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);

  glClearDepth(1.0f);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  mat4_perspective(perspectiveProjectionMatrix, 45.0f, 800.0f / 600.0f, 0.1f,
                   100.0f);

  return 0;
}

- (void)printGLInfo {
  fprintf(gpFile, "OpenGL Info\n");
  fprintf(gpFile, "OpenGL Vendor: %s\n", glGetString(GL_VENDOR));
  fprintf(gpFile, "OpenGL Renderer: %s\n", glGetString(GL_RENDERER));
  fprintf(gpFile, "OpenGL Version: %s\n", glGetString(GL_VERSION));
  fprintf(gpFile, "OpenGL Shading Language Version: %s\n",
          glGetString(GL_SHADING_LANGUAGE_VERSION));
}

- (void)resize:(int)width:(int)height {
  if (height == 0)
    height = 1;
  glViewport(0, 0, (GLsizei)width, (GLsizei)height);

  mat4_perspective(perspectiveProjectionMatrix, 45.0f,
                   (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

- (void)display {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glUseProgram(shaderProgramObject);

  mat4 modelViewMatrix;
  mat4 translationMatrix;
  mat4 modelViewProjectionMatrix;

  mat4_identity(modelViewMatrix);
  mat4_identity(translationMatrix);
  mat4_identity(modelViewProjectionMatrix);

  mat4_translate(translationMatrix, 0.0f, 0.0f, -3.0f);

  // modelViewMatrix = translationMatrix;
  for (int i = 0; i < 16; i++) {
    modelViewMatrix[i] = translationMatrix[i];
  }

  mat4_multiply(modelViewProjectionMatrix, perspectiveProjectionMatrix,
                modelViewMatrix);

  glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

  glUniform1i(numberOfLineSegmentsUniform, uiNumberOfLineSegment);
  glUniform1i(numberOfLineStripsUniform, 1);
  glUniform4f(lineColorUniform, 1.0f, 1.0f, 0.0f, 1.0f);

  glBindVertexArray(vao);

  glPatchParameteri(GL_PATCH_VERTICES, 4);
  glDrawArrays(GL_PATCHES, 0, 4);

  glBindVertexArray(0);

  glUseProgram(0);
}

- (void)myUpdate {
}

- (void)uninitialize {
  if (vao) {
    glDeleteVertexArrays(1, &vao);
    vao = 0;
  }

  if (vbo_position) {
    glDeleteBuffers(1, &vbo_position);
    vbo_position = 0;
  }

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
          pShaders[i] = 0;
        }
        free(pShaders);
      }
    }

    glDeleteProgram(shaderProgramObject);
    shaderProgramObject = 0;
    glUseProgram(0);
  }
}

- (void)dealloc {
  [super dealloc];
}

@end
