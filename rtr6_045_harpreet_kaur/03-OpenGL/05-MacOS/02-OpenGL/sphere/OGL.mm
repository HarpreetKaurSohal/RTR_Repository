#import <Cocoa/Cocoa.h>           //like Windows.h
#import <Foundation/Foundation.h> //like stdio.h

// for graphics
#include "Sphere.h"
#import "vmath.h"
#import <OpenGL/gl3.h> //in mac PP started when they had MacOS 3.x therefore 3
#import <OpenGL/gl3ext.h>
#import <QuartzCore/CVDisplayLink.h>

// Sphere implementation to satisfy Sphere.h
extern "C" void getSphereVertexData(float spherePositionCoords[2883],
                                    float sphereNormalCoords[2883],
                                    float sphereTexCoords[1922],
                                    unsigned short sphereElements[5400]) {
  int i, j;
  int slices = 30;
  int stacks = 30;
  float radius = 1.0f;

  int posCount = 0;
  int texCount = 0;
  for (i = 0; i <= stacks; i++) {
    float lat0 = M_PI * (-0.5 + (float)(i) / stacks);
    float z0 = radius * sin(lat0);
    float r0 = radius * cos(lat0);

    for (j = 0; j <= slices; j++) {
      float lng = 2 * M_PI * (float)(j) / slices;
      float x = r0 * cos(lng);
      float y = r0 * sin(lng);

      if (posCount < 2883) {
        spherePositionCoords[posCount] = x;
        sphereNormalCoords[posCount] = x / radius;
        posCount++;
        spherePositionCoords[posCount] = y;
        sphereNormalCoords[posCount] = y / radius;
        posCount++;
        spherePositionCoords[posCount] = z0;
        sphereNormalCoords[posCount] = z0 / radius;
        posCount++;
      }

      if (texCount < 1922) {
        sphereTexCoords[texCount++] = (float)j / slices;
        sphereTexCoords[texCount++] = (float)i / stacks;
      }
    }
  }

  int elCount = 0;
  for (i = 0; i < stacks; i++) {
    for (j = 0; j < slices; j++) {
      int first = (i * (slices + 1)) + j;
      int second = first + slices + 1;

      if (elCount < 5400) {
        sphereElements[elCount++] = first;
        sphereElements[elCount++] = second;
        sphereElements[elCount++] = first + 1;

        sphereElements[elCount++] = second;
        sphereElements[elCount++] = second + 1;
        sphereElements[elCount++] = first + 1;
      }
    }
  }
}

extern "C" unsigned int getNumberOfSphereVertices(void) {
  return (30 + 1) * (30 + 1);
}
extern "C" unsigned int getNumberOfSphereElements(void) { return 30 * 30 * 6; }

enum {
  AMC_ATTRIBUTE_POSITION = 0,
  AMC_ATTRIBUTE_NORMAL,
};

// global function declaration
extern "C" CVReturn myDisplayLinkCallback(CVDisplayLinkRef, const CVTimeStamp *,
                                          const CVTimeStamp *, CVOptionFlags,
                                          CVOptionFlags *, void *);

// Global variable
FILE *gpFile = nil;

@interface AppDelegate : NSObject <NSApplicationDelegate, NSWindowDelegate>
@end

@interface GLView : NSOpenGLView
- (void)uninitialize; // for making the function public to use in
                      // windowWillClose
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

@implementation GLView
// global variables
{
@private
  CVDisplayLinkRef displayLink;

  GLuint shaderProgramObject;

  GLuint vao;
  GLuint vbo_position;
  GLuint vbo_normal;
  GLuint vbo_element;

  GLuint modelMatrixUniform;
  GLuint viewMatrixUniform;
  GLuint projectionMatrixUniform;

  mat4 perspectiveProjectionMatrix;

  float sphere_vertices[2883];
  float sphere_normals[2883];
  float sphere_textures[1922];
  unsigned short sphere_elements[5400];
  int gNumVertices;
  int gNumElements;

  // light variables
  GLuint laUniform;
  GLuint ldUniform;
  GLuint lsUniform;
  GLuint kaUniform;
  GLuint kdUniform;
  GLuint ksUniform;
  GLuint materialShininessUniform;
  GLuint lightPositionUniform;
  GLuint LKeyPressedUniform;
  BOOL bLight;

  GLfloat lightAmbient[4];
  GLfloat lightDiffused[4];
  GLfloat lightSpecular[4];
  GLfloat lightPosition[4];
  GLfloat materialAmbient[4];
  GLfloat materialDiffused[4];
  GLfloat materialSpecular[4];
  GLfloat materialShininess;
}

- (id)initWithFrame:(NSRect)frame {
  // code
  self = [super initWithFrame:frame];

  if (self) {
    [[self window] setContentView:self];

    // Initializing variables
    bLight = FALSE;
    gNumVertices = 0;
    gNumElements = 0;

    lightAmbient[0] = 0.0f;
    lightAmbient[1] = 0.0f;
    lightAmbient[2] = 0.0f;
    lightAmbient[3] = 1.0f;
    lightDiffused[0] = 1.0f;
    lightDiffused[1] = 1.0f;
    lightDiffused[2] = 1.0f;
    lightDiffused[3] = 1.0f;
    lightSpecular[0] = 1.0f;
    lightSpecular[1] = 1.0f;
    lightSpecular[2] = 1.0f;
    lightSpecular[3] = 1.0f;
    lightPosition[0] = 100.0f;
    lightPosition[1] = 100.0f;
    lightPosition[2] = 100.0f;
    lightPosition[3] = 1.0f;

    materialAmbient[0] = 0.0f;
    materialAmbient[1] = 0.0f;
    materialAmbient[2] = 0.0f;
    materialAmbient[3] = 1.0f;
    materialDiffused[0] = 1.0f;
    materialDiffused[1] = 1.0f;
    materialDiffused[2] = 1.0f;
    materialDiffused[3] = 1.0f;
    materialSpecular[0] = 1.0f;
    materialSpecular[1] = 1.0f;
    materialSpecular[2] = 1.0f;
    materialSpecular[3] = 1.0f;
    materialShininess = 50.0f;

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
    NSColor *backgroundColor = [NSColor blackColor];
    struct CGColor *bgColor = [backgroundColor CGColor];
    [[self layer] setBackgroundColor:bgColor];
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
  CVDisplayLinkSetOutputCallback(displayLink, &myDisplayLinkCallback, self);
  // convert NS pixel format to CGl pixel format
  CGLPixelFormatObj cglPixelFormat =
      (CGLPixelFormatObj)[[self pixelFormat] CGLPixelFormatObj];
  // convert NS opengl format to CGl opengl format
  CGLContextObj cglContext =
      (CGLContextObj)[[self openGLContext] CGLContextObj];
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
  CGLLockContext((CGLContextObj)[[self openGLContext] CGLContextObj]);

  NSRect viewRect = [self bounds];
  int width = (int)viewRect.size.width;
  int height = (int)viewRect.size.height;
  [self resize:width:height];
  CGLUnlockContext((CGLContextObj)[[self openGLContext] CGLContextObj]);
}

- (void)drawView {
  // code
  [[self openGLContext] makeCurrentContext];
  CGLLockContext((CGLContextObj)[[self openGLContext] CGLContextObj]);
  [self display];
  [self myUpdate];
  // double buffer = swapBuffers
  CGLFlushDrawable((CGLContextObj)[[self openGLContext] CGLContextObj]);

  CGLUnlockContext((CGLContextObj)[[self openGLContext] CGLContextObj]);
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
  case 'L':
  case 'l':
    if (bLight == FALSE) {
      bLight = TRUE;
    } else {
      bLight = FALSE;
    }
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
  GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

  const GLchar *vertexShaderSourceCode =
      "#version 410 core\n"
      "in vec4 aPosition;\n"
      "in vec3 aNormal;\n"
      "uniform mat4 uModelMatrix;\n"
      "uniform mat4 uViewMatrix;\n"
      "uniform mat4 uProjectionMatrix;\n"
      "uniform vec3 uLa;\n"
      "uniform vec3 uLd;\n"
      "uniform vec3 uLs;\n"
      "uniform vec3 uKa;\n"
      "uniform vec3 uKd;\n"
      "uniform vec3 uKs;\n"
      "uniform float uMaterialShininess;\n"
      "uniform vec4 uLightPosition;\n"
      "uniform int uLKeyPress;\n"
      "out vec3 out_phong_ads_light;\n"
      "void main(void) {\n"
      "gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n"
      "if(uLKeyPress == 1)\n"
      "{\n"
      "vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n"
      "mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n"
      "vec3 transformedNormal = normalize(normalMatrix*aNormal);\n"
      "vec3 lightDirection = normalize(vec3(uLightPosition - "
      "eyeCoordinates));\n"
      "vec3 ambientLight = uLa*uKa;\n"
      "vec3 diffusedLight = uLd*uKd*max(dot(lightDirection, "
      "transformedNormal), 0.0f);\n"
      "vec3 reflectionVector = reflect(-lightDirection, transformedNormal);\n"
      "vec3 viewerVector = normalize(-eyeCoordinates.xyz);\n"
      "vec3 specularLight = uLs*uKs*pow(max(dot(reflectionVector, "
      "viewerVector), 0.0f), uMaterialShininess);\n"
      "out_phong_ads_light = ambientLight+diffusedLight+specularLight;\n"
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
        [self uninitialize];
        [NSApp terminate:self];
      }
    }
  }

  // Fragment Shader
  GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);

  const GLchar *fragmentShaderSourceCode =
      "#version 410 core\n"
      "in vec3 out_phong_ads_light;\n"
      "out vec4 FragColor;\n"
      "void main(void) \n"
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
        [self uninitialize];
        [NSApp terminate:self];
      }
    }
  }

  modelMatrixUniform =
      glGetUniformLocation(shaderProgramObject, "uModelMatrix");
  viewMatrixUniform = glGetUniformLocation(shaderProgramObject, "uViewMatrix");
  projectionMatrixUniform =
      glGetUniformLocation(shaderProgramObject, "uProjectionMatrix");
  laUniform = glGetUniformLocation(shaderProgramObject, "uLa");
  ldUniform = glGetUniformLocation(shaderProgramObject, "uLd");
  lsUniform = glGetUniformLocation(shaderProgramObject, "uLs");
  kaUniform = glGetUniformLocation(shaderProgramObject, "uKa");
  kdUniform = glGetUniformLocation(shaderProgramObject, "uKd");
  ksUniform = glGetUniformLocation(shaderProgramObject, "uKs");
  lightPositionUniform =
      glGetUniformLocation(shaderProgramObject, "uLightPosition");
  materialShininessUniform =
      glGetUniformLocation(shaderProgramObject, "uMaterialShininess");
  LKeyPressedUniform = glGetUniformLocation(shaderProgramObject, "uLKeyPress");

  getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures,
                      sphere_elements);
  gNumVertices = getNumberOfSphereVertices();
  gNumElements = getNumberOfSphereElements();

  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  // position
  glGenBuffers(1, &vbo_position);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_position);
  glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_vertices), sphere_vertices,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // normals
  glGenBuffers(1, &vbo_normal);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_normal);
  glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_normals), sphere_normals,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // element vbo
  glGenBuffers(1, &vbo_element);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sphere_elements),
               sphere_elements, GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

  glBindVertexArray(0);

  // depth related function calls
  glClearDepth(1.0f);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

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

  // perspective projection, glMatrixMode
  mat4_perspective(perspectiveProjectionMatrix, 45.0f,
                   (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

- (void)display {
  // code
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glUseProgram(shaderProgramObject);

  mat4 modelMatrix;
  mat4 viewMatrix;
  mat4_identity(modelMatrix);
  mat4_identity(viewMatrix);

  mat4_translate(modelMatrix, 0.0f, 0.0f, -3.0f);

  glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, modelMatrix);
  glUniformMatrix4fv(viewMatrixUniform, 1, GL_FALSE, viewMatrix);
  glUniformMatrix4fv(projectionMatrixUniform, 1, GL_FALSE,
                     perspectiveProjectionMatrix);

  if (bLight == TRUE) {
    glUniform3fv(laUniform, 1, lightAmbient);
    glUniform3fv(ldUniform, 1, lightDiffused);
    glUniform3fv(lsUniform, 1, lightSpecular);
    glUniform3fv(kaUniform, 1, materialAmbient);
    glUniform3fv(kdUniform, 1, materialDiffused);
    glUniform3fv(ksUniform, 1, materialSpecular);
    glUniform1f(materialShininessUniform, materialShininess);
    glUniform4fv(lightPositionUniform, 1, lightPosition);
    glUniform1i(LKeyPressedUniform, 1);
  } else {
    glUniform1i(LKeyPressedUniform, 0);
  }

  glBindVertexArray(vao);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element);
  glDrawElements(GL_TRIANGLES, gNumElements, GL_UNSIGNED_SHORT, 0);
  glBindVertexArray(0);

  glUseProgram(0);
}

- (void)myUpdate {
  // code
}

- (void)uninitialize {
  // code
  if (vao) {
    glDeleteVertexArrays(1, &vao);
    vao = 0;
  }
  // free vbo of element
  if (vbo_element) {
    glDeleteBuffers(1, &vbo_element);
    vbo_element = 0;
  }
  // free vbo of normal
  if (vbo_normal) {
    glDeleteBuffers(1, &vbo_normal);
    vbo_normal = 0;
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
  // code
  //  [text release]; //NSString is a special variable, so event if its global
  //  we don't need to release it or alloc it while using it.
  [super dealloc];
}

@end

// Implementation of the callback
CVReturn myDisplayLinkCallback(CVDisplayLinkRef displayLink,
                               const CVTimeStamp *now,
                               const CVTimeStamp *outputTime,
                               CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
                               void *displayLinkContext) {
  CVReturn result = [(GLView *)displayLinkContext getFrameForTime:outputTime];
  return (result);
}