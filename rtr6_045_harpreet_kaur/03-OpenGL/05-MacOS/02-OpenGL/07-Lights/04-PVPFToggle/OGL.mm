#import <Cocoa/Cocoa.h>
#import <Foundation/Foundation.h>

#include <initializer_list>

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

// Lighting mode enum
typedef enum {
  LIGHTING_NONE = 0,
  LIGHTING_PER_VERTEX = 1,
  LIGHTING_PER_FRAGMENT = 2,
} LightingMode;

CVReturn myDisplayLinkCallback(CVDisplayLinkRef, const CVTimeStamp *,
                               const CVTimeStamp *, CVOptionFlags,
                               CVOptionFlags *, void *);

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

  GLuint pvShaderProgram;
  GLuint pfShaderProgram;

  GLuint vao;
  GLuint vbo_position;
  GLuint vbo_normal;
  GLuint vbo_element;

  // Per-Vertex uniform locations
  GLuint pv_modelMatrixUniform;
  GLuint pv_viewMatrixUniform;
  GLuint pv_projectionMatrixUniform;
  GLuint pv_laUniform;
  GLuint pv_ldUniform;
  GLuint pv_lsUniform;
  GLuint pv_kaUniform;
  GLuint pv_kdUniform;
  GLuint pv_ksUniform;
  GLuint pv_materialShininessUniform;
  GLuint pv_lightPositionUniform;
  GLuint pv_LKeyPressedUniform;

  // Per-Fragment uniform locations
  GLuint pf_modelMatrixUniform;
  GLuint pf_viewMatrixUniform;
  GLuint pf_projectionMatrixUniform;
  GLuint pf_laUniform;
  GLuint pf_ldUniform;
  GLuint pf_lsUniform;
  GLuint pf_kaUniform;
  GLuint pf_kdUniform;
  GLuint pf_ksUniform;
  GLuint pf_materialShininessUniform;
  GLuint pf_lightPositionUniform;
  GLuint pf_LKeyPressedUniform;

  mat4 perspectiveProjectionMatrix;

  float sphere_vertices[2883];
  float sphere_normals[2883];
  float sphere_textures[1922];
  unsigned short sphere_elements[5400];
  int gNumVertices;
  int gNumElements;

  // Shared light / material data
  GLfloat lightAmbient[4];
  GLfloat lightDiffused[4];
  GLfloat lightSpecular[4];
  GLfloat lightPosition[4];
  GLfloat materialAmbient[4];
  GLfloat materialDiffused[4];
  GLfloat materialSpecular[4];
  GLfloat materialShininess;

  // Active lighting mode
  LightingMode lightingMode;
}

- (id)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    [[self window] setContentView:self];

    lightingMode = LIGHTING_NONE;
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
      fprintf(gpFile, "NSOpenGLPixelFormat cannot be created.\n");
      [self uninitialize];
      [self release];
      [NSApp terminate:self];
    }

    NSOpenGLContext *glContext =
        [[[NSOpenGLContext alloc] initWithFormat:pixelFormat
                                    shareContext:nil] autorelease];
    if (glContext == nil) {
      fprintf(gpFile, "NSOpenGLContext cannot be created.\n");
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
  NSRect r = [self bounds];
  [self resize:(int)r.size.width:(int)r.size.height];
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
  case 27: // ESC
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
    break;
  case ' ': // Space bar — turn off lighting
    lightingMode = LIGHTING_NONE;
    fprintf(gpFile, "Lighting OFF\n");
    break;
  case 'V':
  case 'v':
    lightingMode = LIGHTING_PER_VERTEX;
    fprintf(gpFile, "Per-Vertex lighting ON\n");
    break;
  case 'F':
  case 'f':
    lightingMode = LIGHTING_PER_FRAGMENT;
    fprintf(gpFile, "Per-Fragment lighting ON\n");
    break;
  default:
    break;
  }
}

- (void)mouseDown:(NSEvent *)event {
}

- (int)initialize {
  [self printGLInfo];

  const GLchar *pvVertSrc =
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
      "    gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * "
      "aPosition;\n"
      "    if (uLKeyPress == 1) {\n"
      "        vec4 eyeCoords         = uViewMatrix * uModelMatrix * "
      "aPosition;\n"
      "        mat3 normalMatrix      = mat3(uViewMatrix * uModelMatrix);\n"
      "        vec3 transformedNormal = normalize(normalMatrix * aNormal);\n"
      "        vec3 lightDir          = normalize(vec3(uLightPosition - "
      "eyeCoords));\n"
      "        vec3 ambient           = uLa * uKa;\n"
      "        vec3 diffuse           = uLd * uKd * max(dot(lightDir, "
      "transformedNormal), 0.0);\n"
      "        vec3 reflectVec        = reflect(-lightDir, "
      "transformedNormal);\n"
      "        vec3 viewerVec         = normalize(-eyeCoords.xyz);\n"
      "        vec3 specular          = uLs * uKs * pow(max(dot(reflectVec, "
      "viewerVec), 0.0), uMaterialShininess);\n"
      "        out_phong_ads_light    = ambient + diffuse + specular;\n"
      "    } else {\n"
      "        out_phong_ads_light = vec3(1.0, 1.0, 1.0);\n"
      "    }\n"
      "}\n";

  const GLchar *pvFragSrc = "#version 410 core\n"
                            "in vec3 out_phong_ads_light;\n"
                            "out vec4 FragColor;\n"
                            "void main(void) {\n"
                            "    FragColor = vec4(out_phong_ads_light, 1.0);\n"
                            "}\n";

  pvShaderProgram = [self compileAndLinkVert:pvVertSrc
                                        frag:pvFragSrc
                                       label:"PerVertex"];
  if (pvShaderProgram == 0)
    return -1;

  pv_modelMatrixUniform = glGetUniformLocation(pvShaderProgram, "uModelMatrix");
  pv_viewMatrixUniform = glGetUniformLocation(pvShaderProgram, "uViewMatrix");
  pv_projectionMatrixUniform =
      glGetUniformLocation(pvShaderProgram, "uProjectionMatrix");
  pv_laUniform = glGetUniformLocation(pvShaderProgram, "uLa");
  pv_ldUniform = glGetUniformLocation(pvShaderProgram, "uLd");
  pv_lsUniform = glGetUniformLocation(pvShaderProgram, "uLs");
  pv_kaUniform = glGetUniformLocation(pvShaderProgram, "uKa");
  pv_kdUniform = glGetUniformLocation(pvShaderProgram, "uKd");
  pv_ksUniform = glGetUniformLocation(pvShaderProgram, "uKs");
  pv_lightPositionUniform =
      glGetUniformLocation(pvShaderProgram, "uLightPosition");
  pv_materialShininessUniform =
      glGetUniformLocation(pvShaderProgram, "uMaterialShininess");
  pv_LKeyPressedUniform = glGetUniformLocation(pvShaderProgram, "uLKeyPress");

  const GLchar *pfVertSrc =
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
      "    gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * "
      "aPosition;\n"
      "    if (uLKeyPress == 1) {\n"
      "        vec4 eyeCoords            = uViewMatrix * uModelMatrix * "
      "aPosition;\n"
      "        mat3 normalMatrix         = mat3(uViewMatrix * uModelMatrix);\n"
      "        out_transformedNormal = normalMatrix * aNormal;\n"
      "        out_lightDirection    = vec3(uLightPosition - eyeCoords);\n"
      "        out_viewerVector      = -eyeCoords.xyz;\n"
      "    } else {\n"
      "        out_transformedNormal = vec3(0.0);\n"
      "        out_lightDirection    = vec3(0.0);\n"
      "        out_viewerVector      = vec3(0.0);\n"
      "    }\n"
      "}\n";

  const GLchar *pfFragSrc =
      "#version 410 core\n"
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
      "void main(void) {\n"
      "    vec3 phong_ads_light;\n"
      "    if (uLKeyPress == 1) {\n"
      "        vec3 norm      = normalize(out_transformedNormal);\n"
      "        vec3 lightDir  = normalize(out_lightDirection);\n"
      "        vec3 viewDir   = normalize(out_viewerVector);\n"
      "        vec3 ambient   = uLa * uKa;\n"
      "        vec3 diffuse   = uLd * uKd * max(dot(lightDir, norm), 0.0);\n"
      "        vec3 reflectV  = reflect(-lightDir, norm);\n"
      "        vec3 specular  = uLs * uKs * pow(max(dot(reflectV, viewDir), "
      "0.0), uMaterialShininess);\n"
      "        phong_ads_light = ambient + diffuse + specular;\n"
      "    } else {\n"
      "        phong_ads_light = vec3(1.0, 1.0, 1.0);\n"
      "    }\n"
      "    FragColor = vec4(phong_ads_light, 1.0);\n"
      "}\n";

  pfShaderProgram = [self compileAndLinkVert:pfVertSrc
                                        frag:pfFragSrc
                                       label:"PerFragment"];
  if (pfShaderProgram == 0)
    return -1;

  pf_modelMatrixUniform = glGetUniformLocation(pfShaderProgram, "uModelMatrix");
  pf_viewMatrixUniform = glGetUniformLocation(pfShaderProgram, "uViewMatrix");
  pf_projectionMatrixUniform =
      glGetUniformLocation(pfShaderProgram, "uProjectionMatrix");
  pf_laUniform = glGetUniformLocation(pfShaderProgram, "uLa");
  pf_ldUniform = glGetUniformLocation(pfShaderProgram, "uLd");
  pf_lsUniform = glGetUniformLocation(pfShaderProgram, "uLs");
  pf_kaUniform = glGetUniformLocation(pfShaderProgram, "uKa");
  pf_kdUniform = glGetUniformLocation(pfShaderProgram, "uKd");
  pf_ksUniform = glGetUniformLocation(pfShaderProgram, "uKs");
  pf_lightPositionUniform =
      glGetUniformLocation(pfShaderProgram, "uLightPosition");
  pf_materialShininessUniform =
      glGetUniformLocation(pfShaderProgram, "uMaterialShininess");
  pf_LKeyPressedUniform = glGetUniformLocation(pfShaderProgram, "uLKeyPress");

  getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures,
                      sphere_elements);
  gNumVertices = getNumberOfSphereVertices();
  gNumElements = getNumberOfSphereElements();
  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  glGenBuffers(1, &vbo_position);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_position);
  glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_vertices), sphere_vertices,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glGenBuffers(1, &vbo_normal);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_normal);
  glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_normals), sphere_normals,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glGenBuffers(1, &vbo_element);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(sphere_elements),
               sphere_elements, GL_STATIC_DRAW);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

  glBindVertexArray(0);

  glClearDepth(1.0f);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  perspectiveProjectionMatrix = mat4::identity();

  fprintf(
      gpFile,
      "Initialized. Press V = Per-Vertex | F = Per-Fragment | Space = Off\n");

  return 0;
}

- (GLuint)compileAndLinkVert:(const GLchar *)vertSrc
                        frag:(const GLchar *)fragSrc
                       label:(const char *)label {
  GLuint vs = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vs, 1, &vertSrc, NULL);
  glCompileShader(vs);

  GLint status = 0;
  glGetShaderiv(vs, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    GLint len = 0;
    glGetShaderiv(vs, GL_INFO_LOG_LENGTH, &len);
    if (len > 0) {
      char *log = (char *)malloc(len);
      glGetShaderInfoLog(vs, len, NULL, log);
      fprintf(gpFile, "[%s] Vertex shader compile error: %s\n", label, log);
      free(log);
    }
    glDeleteShader(vs);
    return 0;
  }

  // Fragment shader
  GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fs, 1, &fragSrc, NULL);
  glCompileShader(fs);

  status = 0;
  glGetShaderiv(fs, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    GLint len = 0;
    glGetShaderiv(fs, GL_INFO_LOG_LENGTH, &len);
    if (len > 0) {
      char *log = (char *)malloc(len);
      glGetShaderInfoLog(fs, len, NULL, log);
      fprintf(gpFile, "[%s] Fragment shader compile error: %s\n", label, log);
      free(log);
    }
    glDeleteShader(vs);
    glDeleteShader(fs);
    return 0;
  }

  // Link
  GLuint prog = glCreateProgram();
  glAttachShader(prog, vs);
  glAttachShader(prog, fs);

  // Bind attribute locations BEFORE first link
  glBindAttribLocation(prog, AMC_ATTRIBUTE_POSITION, "aPosition");
  glBindAttribLocation(prog, AMC_ATTRIBUTE_NORMAL, "aNormal");

  glLinkProgram(prog);

  status = 0;
  glGetProgramiv(prog, GL_LINK_STATUS, &status);
  if (status == GL_FALSE) {
    GLint len = 0;
    glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &len);
    if (len > 0) {
      char *log = (char *)malloc(len);
      glGetProgramInfoLog(prog, len, NULL, log);
      fprintf(gpFile, "[%s] Program link error: %s\n", label, log);
      free(log);
    }
    glDetachShader(prog, vs);
    glDeleteShader(vs);
    glDetachShader(prog, fs);
    glDeleteShader(fs);
    glDeleteProgram(prog);
    return 0;
  }

  // Shaders can be detached and deleted after successful link
  glDetachShader(prog, vs);
  glDeleteShader(vs);
  glDetachShader(prog, fs);
  glDeleteShader(fs);

  return prog;
}

- (void)printGLInfo {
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

  GLuint prog = 0;
  BOOL lightOn = (lightingMode != LIGHTING_NONE);

  if (lightingMode == LIGHTING_PER_VERTEX)
    prog = pvShaderProgram;
  else
    prog =
        pfShaderProgram; // also used for LIGHTING_NONE (just sends LKeyPress=0)

  glUseProgram(prog);

  // Build matrices
  mat4 modelMatrix = vmath::translate(0.0f, 0.0f, -3.0f);
  mat4 viewMatrix = mat4::identity();

  // Pick the right uniform set
  GLuint uModel, uView, uProj, uLa, uLd, uLs, uKa, uKd, uKs, uShin, uLPos,
      uLKey;

  if (lightingMode == LIGHTING_PER_VERTEX) {
    uModel = pv_modelMatrixUniform;
    uView = pv_viewMatrixUniform;
    uProj = pv_projectionMatrixUniform;
    uLa = pv_laUniform;
    uLd = pv_ldUniform;
    uLs = pv_lsUniform;
    uKa = pv_kaUniform;
    uKd = pv_kdUniform;
    uKs = pv_ksUniform;
    uShin = pv_materialShininessUniform;
    uLPos = pv_lightPositionUniform;
    uLKey = pv_LKeyPressedUniform;
  } else {
    uModel = pf_modelMatrixUniform;
    uView = pf_viewMatrixUniform;
    uProj = pf_projectionMatrixUniform;
    uLa = pf_laUniform;
    uLd = pf_ldUniform;
    uLs = pf_lsUniform;
    uKa = pf_kaUniform;
    uKd = pf_kdUniform;
    uKs = pf_ksUniform;
    uShin = pf_materialShininessUniform;
    uLPos = pf_lightPositionUniform;
    uLKey = pf_LKeyPressedUniform;
  }

  glUniformMatrix4fv(uModel, 1, GL_FALSE, modelMatrix);
  glUniformMatrix4fv(uView, 1, GL_FALSE, viewMatrix);
  glUniformMatrix4fv(uProj, 1, GL_FALSE, perspectiveProjectionMatrix);

  if (lightOn) {
    glUniform3fv(uLa, 1, lightAmbient);
    glUniform3fv(uLd, 1, lightDiffused);
    glUniform3fv(uLs, 1, lightSpecular);
    glUniform3fv(uKa, 1, materialAmbient);
    glUniform3fv(uKd, 1, materialDiffused);
    glUniform3fv(uKs, 1, materialSpecular);
    glUniform1f(uShin, materialShininess);
    glUniform4fv(uLPos, 1, lightPosition);
    glUniform1i(uLKey, 1);
  } else {
    glUniform1i(uLKey, 0);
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

  for (GLuint prog : {pvShaderProgram, pfShaderProgram}) {
    if (!prog)
      continue;
    glUseProgram(prog);
    GLsizei count = 0;
    glGetAttachedShaders(prog, 0, &count, NULL);
    if (count > 0) {
      GLuint *shaders = (GLuint *)malloc(sizeof(GLuint) * count);
      if (shaders) {
        glGetAttachedShaders(prog, count, &count, shaders);
        for (GLsizei i = 0; i < count; i++) {
          glDetachShader(prog, shaders[i]);
          glDeleteShader(shaders[i]);
        }
        free(shaders);
      }
    }
    glDeleteProgram(prog);
  }
  pvShaderProgram = pfShaderProgram = 0;
  glUseProgram(0);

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