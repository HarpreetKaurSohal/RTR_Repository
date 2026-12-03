#import "vmath.h"
#import <Cocoa/Cocoa.h>
#import <Foundation/Foundation.h>
#import <OpenGL/gl3.h>
#import <OpenGL/gl3ext.h>
#import <QuartzCore/CVDisplayLink.h>

using namespace vmath;

enum {
  AMC_ATTRIBUTE_POSITION = 0,
  AMC_ATTRIBUTE_NORMAL,
};

@class GLView;

CVReturn myDisplayLinkCallback(CVDisplayLinkRef displayLink,
                               const CVTimeStamp *now,
                               const CVTimeStamp *outputTime,
                               CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
                               void *displayLinkContext);

FILE *gpFile = NULL;

struct Light {
  vec4 ambient;
  vec4 diffuse;
  vec4 specular;
  vec4 position;
};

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

@implementation GLView {
@private
  CVDisplayLinkRef displayLink;

  GLuint vertexShaderObject;
  GLuint fragmentShaderObject;
  GLuint shaderProgramObject;

  GLuint vao_pyramid;
  GLuint vbo_position_pyramid;
  GLuint vbo_normal_pyramid;

  GLuint modelMatrixUniform;
  GLuint viewMatrixUniform;
  GLuint projectionMatrixUniform;

  GLuint laUniform[2];
  GLuint ldUniform[2];
  GLuint lsUniform[2];
  GLuint kaUniform;
  GLuint kdUniform;
  GLuint ksUniform;
  GLuint materialShininessUniform;
  GLuint lightPositionUniform[2];
  GLuint LKeyPressedUniform;

  mat4 perspectiveProjectionMatrix;

  struct Light light[2];

  GLfloat materialAmbient[4];
  GLfloat materialDiffuse[4];
  GLfloat materialSpecular[4];
  GLfloat materialShininess;

  GLfloat anglePyramid;
  BOOL bLight;
  BOOL bAnimation;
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
    NSColor *backgroundColor = [NSColor blackColor];
    struct CGColor *bgColor = [backgroundColor CGColor];
    [[self layer] setBackgroundColor:bgColor];
  }
  return self;
}

- (CVReturn)getFrameForTime:(CVTimeStamp)time {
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
    [self release];
    [NSApp terminate:self];
    break;
  case 'F':
  case 'f':
    [[self window] toggleFullScreen:self];
    break;
  case 'L':
  case 'l':
    if (bLight == TRUE)
      bLight = FALSE;
    else
      bLight = TRUE;
    break;
  case 'A':
  case 'a':
    if (bAnimation == TRUE)
      bAnimation = FALSE;
    else
      bAnimation = TRUE;
    break;
  default:
    break;
  }
}

- (void)mouseDown:(NSEvent *)event {
}

- (int)initialize {
  [self printGLInfo];

  vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

  const GLchar *vertexShaderSourceCode =
      "#version 410 core\n"
      "in vec4 aPosition;\n"
      "in vec3 aNormal;\n"
      "uniform mat4 uModelMatrix;\n"
      "uniform mat4 uViewMatrix;\n"
      "uniform mat4 uProjectionMatrix;\n"
      "uniform vec3 uLa[2];\n"
      "uniform vec3 uLd[2];\n"
      "uniform vec3 uLs[2];\n"
      "uniform vec3 uKa;\n"
      "uniform vec3 uKd;\n"
      "uniform vec3 uKs;\n"
      "uniform float uMaterialShininess;\n"
      "uniform vec4 uLightPosition[2];\n"
      "uniform int uLKeyPress;\n"
      "out vec3 out_phong_ads_light;\n"
      "void main(void) {\n"
      "gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n"
      "if(uLKeyPress == 1)\n"
      "{\n"
      "vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n"
      "mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n"
      "vec3 transformedNormal = normalize(normalMatrix*aNormal);\n"
      "vec3 viewerVector = normalize(-eyeCoordinates.xyz);\n"
      "vec3 lightDirection[2];\n"
      "vec3 ambientLight[2];\n"
      "vec3 diffusedLight[2];\n"
      "vec3 reflectionVector[2];\n"
      "vec3 specularLight[2];\n"
      "out_phong_ads_light = vec3(0.0f,0.0f,0.0f);\n"
      "for(int i = 0; i<2; i++){\n"
      "lightDirection[i] = normalize(vec3(uLightPosition[i] - "
      "eyeCoordinates));\n"
      "ambientLight[i] = uLa[i]*uKa;\n"
      "diffusedLight[i] = uLd[i]*uKd*max(dot(lightDirection[i], "
      "transformedNormal), 0.0);\n"
      "reflectionVector[i] = reflect(-lightDirection[i], transformedNormal);\n"
      "specularLight[i] = uLs[i]*uKs*pow(max(dot(reflectionVector[i], "
      "viewerVector), 0.0), uMaterialShininess);\n"
      "out_phong_ads_light = out_phong_ads_light + ambientLight[i] + "
      "diffusedLight[i] + specularLight[i];\n"
      "}\n"
      "} else {\n"
      "out_phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n"
      "}\n"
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
        [NSApp terminate:self];
      }
    }
  }

  fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

  const GLchar *fragmentShaderSourceCode =
      "#version 410 core\n"
      "in vec3 out_phong_ads_light;\n"
      "out vec4 FragColor;\n"
      "void main(void)\n"
      "{\n"
      "FragColor = vec4(out_phong_ads_light, 1.0f);\n"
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
        [NSApp terminate:self];
      }
    }
  }

  shaderProgramObject = glCreateProgram();
  glAttachShader(shaderProgramObject, vertexShaderObject);
  glAttachShader(shaderProgramObject, fragmentShaderObject);

  glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION,
                       "aPosition");
  glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_NORMAL, "aNormal");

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
        [NSApp terminate:self];
      }
    }
  }

  modelMatrixUniform =
      glGetUniformLocation(shaderProgramObject, "uModelMatrix");
  viewMatrixUniform = glGetUniformLocation(shaderProgramObject, "uViewMatrix");
  projectionMatrixUniform =
      glGetUniformLocation(shaderProgramObject, "uProjectionMatrix");
  laUniform[0] = glGetUniformLocation(shaderProgramObject, "uLa[0]");
  ldUniform[0] = glGetUniformLocation(shaderProgramObject, "uLd[0]");
  lsUniform[0] = glGetUniformLocation(shaderProgramObject, "uLs[0]");
  lightPositionUniform[0] =
      glGetUniformLocation(shaderProgramObject, "uLightPosition[0]");
  laUniform[1] = glGetUniformLocation(shaderProgramObject, "uLa[1]");
  ldUniform[1] = glGetUniformLocation(shaderProgramObject, "uLd[1]");
  lsUniform[1] = glGetUniformLocation(shaderProgramObject, "uLs[1]");
  lightPositionUniform[1] =
      glGetUniformLocation(shaderProgramObject, "uLightPosition[1]");
  kaUniform = glGetUniformLocation(shaderProgramObject, "uKa");
  kdUniform = glGetUniformLocation(shaderProgramObject, "uKd");
  ksUniform = glGetUniformLocation(shaderProgramObject, "uKs");
  materialShininessUniform =
      glGetUniformLocation(shaderProgramObject, "uMaterialShininess");
  LKeyPressedUniform = glGetUniformLocation(shaderProgramObject, "uLKeyPress");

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

  const GLfloat pyramid_normal[] = {
      // front face
      0.0f, 0.4472f, 0.8944f, // front-top
      0.0f, 0.4472f, 0.8944f, // front-left
      0.0f, 0.4472f, 0.8944f, // front-right

      // right face
      0.8944f, 0.4472f, 0.0f, // right-top
      0.8944f, 0.4472f, 0.0f, // right-left
      0.8944f, 0.4472f, 0.0f, // right-right

      // back face
      0.0f, 0.4472f, -0.8944f, // back-top
      0.0f, 0.4472f, -0.8944f, // back-left
      0.0f, 0.4472f, -0.8944f, // back-right

      // left face
      -0.8944f, 0.4472f, 0.0f, // left-top
      -0.8944f, 0.4472f, 0.0f, // left-left
      -0.8944f, 0.4472f, 0.0f, // left-right
  };

  glGenVertexArrays(1, &vao_pyramid);
  glBindVertexArray(vao_pyramid);

  glGenBuffers(1, &vbo_position_pyramid);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_position_pyramid);
  glBufferData(GL_ARRAY_BUFFER, sizeof(pyramidVertices), pyramidVertices,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

  glGenBuffers(1, &vbo_normal_pyramid);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_normal_pyramid);
  glBufferData(GL_ARRAY_BUFFER, sizeof(pyramid_normal), pyramid_normal,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);

  glClearDepth(1.0f);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  perspectiveProjectionMatrix =
      vmath::perspective(45.0f, 800.0f / 600.0f, 0.1f, 100.0f);
  anglePyramid = 0.0f;
  bLight = FALSE;
  bAnimation = FALSE;

  // Light 0 (Red)
  light[0].ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
  light[0].diffuse = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  light[0].specular = vec4(1.0f, 0.0f, 0.0f, 1.0f);
  light[0].position = vec4(2.0f, 1.0f, 1.0f, 0.0f);

  // Light 1 (Blue)
  light[1].ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
  light[1].diffuse = vec4(0.0f, 0.0f, 1.0f, 1.0f);
  light[1].specular = vec4(0.0f, 0.0f, 1.0f, 1.0f);
  light[1].position = vec4(-2.0f, 1.0f, 1.0f, 0.0f);

  materialAmbient[0] = 0.0f;
  materialAmbient[1] = 0.0f;
  materialAmbient[2] = 0.0f;
  materialAmbient[3] = 1.0f;
  materialDiffuse[0] = 1.0f;
  materialDiffuse[1] = 1.0f;
  materialDiffuse[2] = 1.0f;
  materialDiffuse[3] = 1.0f;
  materialSpecular[0] = 1.0f;
  materialSpecular[1] = 1.0f;
  materialSpecular[2] = 1.0f;
  materialSpecular[3] = 1.0f;
  materialShininess = 50.0f;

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

  perspectiveProjectionMatrix =
      vmath::perspective(45.0f, (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

- (void)display {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glUseProgram(shaderProgramObject);

  mat4 modelMatrix = mat4::identity();
  mat4 viewMatrix = mat4::identity();
  mat4 translationMatrix = mat4::identity();
  mat4 rotationMatrix = mat4::identity();

  translationMatrix = vmath::translate(0.0f, 0.0f, -4.0f);
  rotationMatrix = vmath::rotate(anglePyramid, 0.0f, 1.0f, 0.0f);
  modelMatrix = translationMatrix * rotationMatrix;

  glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, modelMatrix);
  glUniformMatrix4fv(viewMatrixUniform, 1, GL_FALSE, viewMatrix);
  glUniformMatrix4fv(projectionMatrixUniform, 1, GL_FALSE,
                     perspectiveProjectionMatrix);

  if (bLight == TRUE) {
    glUniform3fv(laUniform[0], 1, light[0].ambient);
    glUniform3fv(ldUniform[0], 1, light[0].diffuse);
    glUniform3fv(lsUniform[0], 1, light[0].specular);
    glUniform4fv(lightPositionUniform[0], 1, light[0].position);

    glUniform3fv(laUniform[1], 1, light[1].ambient);
    glUniform3fv(ldUniform[1], 1, light[1].diffuse);
    glUniform3fv(lsUniform[1], 1, light[1].specular);
    glUniform4fv(lightPositionUniform[1], 1, light[1].position);

    glUniform3fv(kaUniform, 1, materialAmbient);
    glUniform3fv(kdUniform, 1, materialDiffuse);
    glUniform3fv(ksUniform, 1, materialSpecular);
    glUniform1f(materialShininessUniform, materialShininess);

    glUniform1i(LKeyPressedUniform, 1);
  } else {
    glUniform1i(LKeyPressedUniform, 0);
  }

  glBindVertexArray(vao_pyramid);
  glDrawArrays(GL_TRIANGLES, 0, 12);
  glBindVertexArray(0);

  glUseProgram(0);
}

- (void)myUpdate {
  if (bAnimation == TRUE) {
    anglePyramid = anglePyramid + 1.0f;
    if (anglePyramid >= 360.0f) {
      anglePyramid = anglePyramid - 360.0f;
    }
  }
}

- (void)uninitialize {
  if (vao_pyramid) {
    glDeleteVertexArrays(1, &vao_pyramid);
    vao_pyramid = 0;
  }

  if (vbo_position_pyramid) {
    glDeleteBuffers(1, &vbo_position_pyramid);
    vbo_position_pyramid = 0;
  }

  if (vbo_normal_pyramid) {
    glDeleteBuffers(1, &vbo_normal_pyramid);
    vbo_normal_pyramid = 0;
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
