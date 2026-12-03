#import <Cocoa/Cocoa.h>           //like Windows.h
#import <Foundation/Foundation.h> //like stdio.h

// for graphics
#include "Sphere.h"
#import "vmath.h"
#import <OpenGL/gl3.h>
#import <OpenGL/gl3ext.h>
#import <QuartzCore/CVDisplayLink.h>

using namespace vmath;

enum {
  AMC_ATTRIBUTE_POSITION = 0,
  AMC_ATTRIBUTE_NORMAL,
};

// global function declaration
CVReturn myDisplayLinkCallback(CVDisplayLinkRef, const CVTimeStamp *,
                               const CVTimeStamp *, CVOptionFlags,
                               CVOptionFlags *, void *);

// Global variable
FILE *gpFile = nil;

@interface AppDelegate : NSObject <NSApplicationDelegate, NSWindowDelegate>
@end

@interface GLView : NSOpenGLView
- (void)uninitialize;
@end

int main(int argc, const char *argv[]) {
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
  NSApp = [NSApplication sharedApplication];
  [NSApp setDelegate:[[AppDelegate alloc] init]];
  [NSApp run];
  [pool release];
  return 0;
}

@implementation AppDelegate {
  NSWindow *window;
  GLView *glView;
}

- (void)applicationDidFinishLaunching:(NSNotification *)notification {
  NSBundle *appBundle = [NSBundle mainBundle];
  NSString *appDirPath = [appBundle bundlePath];
  NSString *parentDirPath = [appDirPath stringByDeletingLastPathComponent];
  NSString *logFilePath =
      [NSString stringWithFormat:@"%@/log.txt", parentDirPath];
  const char *pszLogFileNameWithPath =
      [logFilePath cStringUsingEncoding:NSASCIIStringEncoding];

  gpFile = fopen(pszLogFileNameWithPath, "w");
  if (gpFile == nil) {
    NSAlert *alert = [[NSAlert alloc] init];
    [alert setAlertStyle:NSAlertStyleCritical];
    [alert setMessageText:@"Failed to create log file"];
    [alert addButtonWithTitle:@"Exit"];
    [alert runModal];
    [alert release];
    [self release];
    [NSApp terminate:self];
  } else {
    fprintf(gpFile, "Program started successfully\n");
  }

  NSRect winRect = NSMakeRect(0.0, 0.0, 800.0, 600.0);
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
  if (gpFile) {
    fprintf(gpFile, "Program terminated successfully\n");
    fclose(gpFile);
    gpFile = NULL;
  }
}

- (void)windowWillClose:(NSNotification *)notification {
  [NSApp terminate:self];
}

- (void)dealloc {
  [glView release];
  [window release];
  [super dealloc];
}

@end

@implementation GLView {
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

  // light uniforms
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
  self = [super initWithFrame:frame];
  if (self) {
    [[self window] setContentView:self];

    // Initialise light / material values
    bLight = FALSE;
    gNumVertices = 0;
    gNumElements = 0;

    lightAmbient[0] = 0.1f;
    lightAmbient[1] = 0.1f;
    lightAmbient[2] = 0.1f;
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
    materialDiffused[0] = 0.5f;
    materialDiffused[1] = 0.2f;
    materialDiffused[2] = 0.7f;
    materialDiffused[3] = 1.0f;
    materialSpecular[0] = 0.7f;
    materialSpecular[1] = 0.7f;
    materialSpecular[2] = 0.7f;
    materialSpecular[3] = 1.0f;
    materialShininess = 128.0f;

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
    NSColor *backgroundColor = [NSColor blackColor];
    struct CGColor *bgColor = [backgroundColor CGColor];
    [[self layer] setBackgroundColor:bgColor];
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
  int width = (int)viewRect.size.width;
  int height = (int)viewRect.size.height;
  [self resize:width:height];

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
  case 'L':
  case 'l':
    bLight = !bLight;
    break;
  default:
    break;
  }
}

- (void)mouseDown:(NSEvent *)event {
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
      "uniform vec4 uLightPosition;\n"
      "uniform int uLKeyPress;\n"
      "out vec3 out_viewerVector;\n"
      "out vec3 out_transformedNormal;\n"
      "out vec3 out_lightDirection;\n"
      "void main(void) {\n"
      "gl_Position = uProjectionMatrix*uViewMatrix*uModelMatrix*aPosition;\n"
      "if(uLKeyPress == 1)\n"
      "{\n"
      "vec4 eyeCoordinates = uViewMatrix*uModelMatrix*aPosition;\n"
      "mat3 normalMatrix = mat3(uViewMatrix*uModelMatrix);\n"
      "out_transformedNormal = normalMatrix*aNormal;\n"
      "out_lightDirection = vec3(uLightPosition - eyeCoordinates);\n"
      "out_viewerVector = -eyeCoordinates.xyz;\n"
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
      "vec3 phong_ads_light;\n"
      "in vec3 out_lightDirection;\n"
      "in vec3 out_transformedNormal;\n"
      "in vec3 out_viewerVector;\n"
      "uniform vec3 uLa;\n"
      "uniform vec3 uLd;\n"
      "uniform vec3 uLs;\n"
      "uniform vec3 uKa;\n"
      "uniform vec3 uKd;\n"
      "uniform vec3 uKs;\n"
      "uniform float uMaterialShininess;\n"
      "uniform int uLKeyPress;\n"
      "out vec4 FragColor;\n"
      "void main(void) \n"
      "{\n"
      "if(uLKeyPress == 1)\n"
      "{\n"
      "vec3 normalisedTransformedNormals = normalize(out_transformedNormal);\n"
      "vec3 normalisedLightDirection = normalize(out_lightDirection);\n"
      "vec3 normalisedViewerVector = normalize(out_viewerVector);\n"
      "vec3 ambientLight = uLa*uKa;\n"
      "vec3 diffusedLight = uLd*uKd*max(dot(normalisedLightDirection, "
      "normalisedTransformedNormals), 0.0f);\n"
      "vec3 reflectionVector = reflect(-normalisedLightDirection, "
      "normalisedTransformedNormals);\n"
      "vec3 specularLight = uLs*uKs*pow(max(dot(reflectionVector, "
      "normalisedViewerVector), 0.0f), uMaterialShininess);\n"
      "phong_ads_light = ambientLight+diffusedLight+specularLight;\n"
      "} else {\n"
      "phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n"
      "}\n"
      "FragColor = vec4(phong_ads_light, 1.0f);\n"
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

  perspectiveProjectionMatrix = mat4::identity();

  return 0;
}

- (void)printGLInfo {
  fprintf(gpFile, "OpenGL Info\n");
  fprintf(gpFile, "OpenGL Vendor:   %s\n", glGetString(GL_VENDOR));
  fprintf(gpFile, "OpenGL Renderer: %s\n", glGetString(GL_RENDERER));
  fprintf(gpFile, "OpenGL Version:  %s\n", glGetString(GL_VERSION));
  fprintf(gpFile, "GLSL Version:    %s\n",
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
  mat4 translationMatrix = vmath::translate(0.0f, 0.0f, -3.0f);
  modelMatrix = translationMatrix;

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
}

- (void)uninitialize {
  if (vao) {
    glDeleteVertexArrays(1, &vao);
    vao = 0;
  }
  if (vbo_element) {
    glDeleteBuffers(1, &vbo_element);
    vbo_element = 0;
  }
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
    GLsizei shaderCount = 0;
    glGetAttachedShaders(shaderProgramObject, 0, &shaderCount, NULL);
    if (shaderCount > 0) {
      GLuint *pShaders = (GLuint *)malloc(sizeof(GLuint) * shaderCount);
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

  if (displayLink) {
    CVDisplayLinkStop(displayLink);
    CVDisplayLinkRelease(displayLink);
    displayLink = NULL;
  }
}

- (void)dealloc {
  [super dealloc];
}

@end

CVReturn myDisplayLinkCallback(CVDisplayLinkRef displayLink,
                               const CVTimeStamp *now,
                               const CVTimeStamp *outputTime,
                               CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
                               void *displayLinkContext) {
  return [(GLView *)displayLinkContext getFrameForTime:outputTime];
}