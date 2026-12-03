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

@implementation GLView {
@private
  CVDisplayLinkRef displayLink;
  GLuint shaderProgramObject;

  GLuint vao[3];
  GLuint vbo_position[3];
  GLuint vbo_element[3];

  float sphere_vertices[2883];
  float sphere_normals[2883];
  float sphere_textures[1922];
  unsigned short sphere_elements[5400];
  int gNumVertices;
  int gNumElements;

  GLuint mvpMatrixUniform;
  GLuint sphereColorUniform;

  mat4 perspectiveProjectionMatrix;

  int shoulder;
  int elbow;
  int wrist;
}

- (id)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    [[self window] setContentView:self];

    gNumVertices = 0;
    gNumElements = 0;
    shoulder = 0;
    elbow = 0;
    wrist = 0;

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
      fprintf(gpFile, "NSOpenGLPixelFormat cannot be created..\n");
      [self uninitialize];
      [self release];
      [NSApp terminate:self];
    }

    NSOpenGLContext *glContext =
        [[[NSOpenGLContext alloc] initWithFormat:pixelFormat
                                    shareContext:nil] autorelease];
    if (glContext == nil) {
      fprintf(gpFile, "NSOpenGLContext cannot be created..\n");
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

- (void)prepareOpenGL {
  [super prepareOpenGL];
  [[self openGLContext] makeCurrentContext];
  GLint swapInterval = 1;
  [[self openGLContext] setValues:&swapInterval
                     forParameter:NSOpenGLCPSwapInterval];
  [self initialize];
  CVDisplayLinkCreateWithActiveCGDisplays(&displayLink);
  CVDisplayLinkSetOutputCallback(displayLink, &myDisplayLinkCallback, self);
  CGLPixelFormatObj cglPixelFormat =
      (CGLPixelFormatObj)[[self pixelFormat] CGLPixelFormatObj];
  CGLContextObj cglContext =
      (CGLContextObj)[[self openGLContext] CGLContextObj];
  CVDisplayLinkSetCurrentCGDisplayFromOpenGLContext(displayLink, cglContext,
                                                    cglPixelFormat);
  CVDisplayLinkStart(displayLink);
}

- (void)reshape {
  [super reshape];
  [[self openGLContext] makeCurrentContext];
  CGLLockContext((CGLContextObj)[[self openGLContext] CGLContextObj]);
  NSRect viewRect = [self bounds];
  [self resize:(int)viewRect.size.width:(int)viewRect.size.height];
  CGLUnlockContext((CGLContextObj)[[self openGLContext] CGLContextObj]);
}

- (void)drawView {
  [[self openGLContext] makeCurrentContext];
  CGLLockContext((CGLContextObj)[[self openGLContext] CGLContextObj]);
  [self display];
  [self myUpdate];
  CGLFlushDrawable((CGLContextObj)[[self openGLContext] CGLContextObj]);
  CGLUnlockContext((CGLContextObj)[[self openGLContext] CGLContextObj]);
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
  case 'S':
    shoulder = (shoulder + 3) % 360;
    break;
  case 's':
    shoulder = (shoulder - 3) % 360;
    break;
  case 'E':
    elbow = (elbow + 3) % 360;
    break;
  case 'e':
    elbow = (elbow - 3) % 360;
    break;
  case 'W':
    wrist = (wrist + 3) % 360;
    break;
  case 'w':
    wrist = (wrist - 3) % 360;
    break;
  default:
    break;
  }
}

- (void)mouseDown:(NSEvent *)event {
}

- (int)initialize {
  fprintf(gpFile, "OpenGL Info\n");
  fprintf(gpFile, "OpenGL Vendor: %s\n", glGetString(GL_VENDOR));
  fprintf(gpFile, "OpenGL Renderer: %s\n", glGetString(GL_RENDERER));
  fprintf(gpFile, "OpenGL Version: %s\n", glGetString(GL_VERSION));
  fprintf(gpFile, "OpenGL Shading Language Version: %s\n",
          glGetString(GL_SHADING_LANGUAGE_VERSION));

  GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
  const GLchar *vertexShaderSourceCode =
      "#version 410 core\n"
      "in vec4 aPosition;\n"
      "uniform mat4 uMVPMatrix;\n"
      "void main(void) {\n"
      "gl_Position = uMVPMatrix * aPosition;\n"
      "}\n";

  glShaderSource(vertexShaderObject, 1, &vertexShaderSourceCode, NULL);
  glCompileShader(vertexShaderObject);

  GLint status = 0;
  glGetShaderiv(vertexShaderObject, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    GLint infoLogLength = 0;
    glGetShaderiv(vertexShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
    if (infoLogLength > 0) {
      char *szInfoLog = (char *)malloc(infoLogLength);
      glGetShaderInfoLog(vertexShaderObject, infoLogLength, NULL, szInfoLog);
      fprintf(gpFile, "VS Error: %s\n", szInfoLog);
      free(szInfoLog);
      [self uninitialize];
      [self release];
      [NSApp terminate:self];
    }
  }

  GLuint fragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
  const GLchar *fragmentShaderSourceCode =
      "#version 410 core\n"
      "out vec4 FragColor;\n"
      "uniform vec3 uSphereColor;\n"
      "void main(void) {\n"
      "FragColor = vec4(1.0f, 1.0f, 1.0f, 1.0f) * vec4(uSphereColor, 1.0f);\n"
      "}\n";

  glShaderSource(fragmentShaderObject, 1, &fragmentShaderSourceCode, NULL);
  glCompileShader(fragmentShaderObject);

  glGetShaderiv(fragmentShaderObject, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    GLint infoLogLength = 0;
    glGetShaderiv(fragmentShaderObject, GL_INFO_LOG_LENGTH, &infoLogLength);
    if (infoLogLength > 0) {
      char *szInfoLog = (char *)malloc(infoLogLength);
      glGetShaderInfoLog(fragmentShaderObject, infoLogLength, NULL, szInfoLog);
      fprintf(gpFile, "FS Error: %s\n", szInfoLog);
      free(szInfoLog);
      [self uninitialize];
      [self release];
      [NSApp terminate:self];
    }
  }

  shaderProgramObject = glCreateProgram();
  glAttachShader(shaderProgramObject, vertexShaderObject);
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
      fprintf(gpFile, "Program Error: %s\n", szInfoLog);
      free(szInfoLog);
      [self uninitialize];
      [self release];
      [NSApp terminate:self];
    }
  }

  mvpMatrixUniform = glGetUniformLocation(shaderProgramObject, "uMVPMatrix");
  sphereColorUniform =
      glGetUniformLocation(shaderProgramObject, "uSphereColor");

  getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures,
                      sphere_elements);
  gNumVertices = getNumberOfSphereVertices();
  gNumElements = getNumberOfSphereElements();

  for (int i = 0; i < 3; i++) {
    glGenVertexArrays(1, &vao[i]);
    glBindVertexArray(vao[i]);

    glGenBuffers(1, &vbo_position[i]);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_position[i]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_vertices), sphere_vertices,
                 GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0,
                          NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    glGenBuffers(1, &vbo_element[i]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element[i]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sphere_elements),
                 sphere_elements, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    glBindVertexArray(0);
  }

  glClearDepth(1.0f);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  mat4_identity(perspectiveProjectionMatrix);

  return 0;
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
  mat4 commonTranslationMatrix;
  mat4 translationMatrix;
  mat4 shoulderMatrixStack;
  mat4 elbowMatrixStack;
  mat4 wristMatrixStack;
  mat4 scaleMatrix;
  mat4 shoulderRotationMatrix;
  mat4 elbowRotationMatrix;
  mat4 wristRotationMatrix;
  mat4 shoulderMatrix;
  mat4 elbowMatrix;
  mat4 wristMatrix;

  mat4_identity(modelViewMatrix);
  mat4_identity(commonTranslationMatrix);
  mat4_identity(translationMatrix);
  mat4_identity(shoulderMatrixStack);
  mat4_identity(elbowMatrixStack);
  mat4_identity(wristMatrixStack);
  mat4_identity(scaleMatrix);
  mat4_identity(shoulderRotationMatrix);
  mat4_identity(elbowRotationMatrix);
  mat4_identity(wristRotationMatrix);
  mat4_identity(shoulderMatrix);
  mat4_identity(elbowMatrix);
  mat4_identity(wristMatrix);

  // commontranslate
  mat4_translate(commonTranslationMatrix, 0.0f, 0.0f, -15.0f);

  // commonColor - skin
  glUniform3f(sphereColorUniform, 0.5f, 0.35f, 0.05f);

  // shoulder related code
  mat4_rotateZ(shoulderRotationMatrix, (float)shoulder);
  mat4_identity(translationMatrix);
  mat4_translate(translationMatrix, 1.0f, 0.0f, 0.0f);
  mat4_multiply(shoulderMatrixStack, shoulderRotationMatrix, translationMatrix);
  mat4_scale(scaleMatrix, 1.0f, 0.4f, 0.4f);
  mat4_multiply(modelViewMatrix, commonTranslationMatrix, shoulderMatrixStack);
  mat4_multiply(modelViewMatrix, modelViewMatrix, scaleMatrix);
  mat4_multiply(shoulderMatrix, perspectiveProjectionMatrix, modelViewMatrix);

  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, shoulderMatrix);

  glBindVertexArray(vao[0]);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element[0]);
  glDrawElements(GL_TRIANGLES, gNumElements, GL_UNSIGNED_SHORT, 0);
  glBindVertexArray(0);

  // elbow related code
  mat4_rotateZ(elbowRotationMatrix, (float)elbow);
  mat4_identity(translationMatrix);
  mat4_translate(translationMatrix, 1.0f, 0.0f, 0.0f);
  mat4_multiply(elbowMatrixStack, shoulderMatrixStack, translationMatrix);
  mat4_multiply(elbowMatrixStack, elbowMatrixStack, elbowRotationMatrix);
  mat4_identity(translationMatrix);
  mat4_translate(translationMatrix, 0.8f, 0.0f, 0.0f);
  mat4_multiply(elbowMatrixStack, elbowMatrixStack, translationMatrix);

  mat4_scale(scaleMatrix, 0.8f, 0.3f, 0.3f);
  mat4_multiply(modelViewMatrix, commonTranslationMatrix, elbowMatrixStack);
  mat4_multiply(modelViewMatrix, modelViewMatrix, scaleMatrix);
  mat4_multiply(elbowMatrix, perspectiveProjectionMatrix, modelViewMatrix);

  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, elbowMatrix);

  glBindVertexArray(vao[1]);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element[1]);
  glDrawElements(GL_TRIANGLES, gNumElements, GL_UNSIGNED_SHORT, 0);
  glBindVertexArray(0);

  // wrist related Code
  mat4_rotateZ(wristRotationMatrix, (float)wrist);
  mat4_identity(translationMatrix);
  mat4_translate(translationMatrix, 0.8f, 0.0f, 0.0f);
  mat4_multiply(wristMatrixStack, elbowMatrixStack, translationMatrix);
  mat4_multiply(wristMatrixStack, wristMatrixStack, wristRotationMatrix);
  mat4_identity(translationMatrix);
  mat4_translate(translationMatrix, 0.6f, 0.0f, 0.0f);
  mat4_multiply(wristMatrixStack, wristMatrixStack, translationMatrix);

  mat4_scale(scaleMatrix, 0.6f, 0.2f, 0.2f);
  mat4_multiply(modelViewMatrix, commonTranslationMatrix, wristMatrixStack);
  mat4_multiply(modelViewMatrix, modelViewMatrix, scaleMatrix);
  mat4_multiply(wristMatrix, perspectiveProjectionMatrix, modelViewMatrix);

  glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, wristMatrix);

  glBindVertexArray(vao[2]);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element[2]);
  glDrawElements(GL_TRIANGLES, gNumElements, GL_UNSIGNED_SHORT, 0);
  glBindVertexArray(0);

  glUseProgram(0);
}

- (void)myUpdate {
}

- (void)uninitialize {
  for (int i = 0; i < 3; i++) {
    if (vao[i]) {
      glDeleteVertexArrays(1, &vao[i]);
      vao[i] = 0;
    }
    if (vbo_element[i]) {
      glDeleteBuffers(1, &vbo_element[i]);
      vbo_element[i] = 0;
    }
    if (vbo_position[i]) {
      glDeleteBuffers(1, &vbo_position[i]);
      vbo_position[i] = 0;
    }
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
