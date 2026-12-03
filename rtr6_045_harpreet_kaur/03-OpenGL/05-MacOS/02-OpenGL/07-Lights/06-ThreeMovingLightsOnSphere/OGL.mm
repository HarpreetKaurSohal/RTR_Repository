#include "Sphere.h"
#import "vmath.h"
#import <Cocoa/Cocoa.h>
#import <Foundation/Foundation.h>
#import <OpenGL/gl3.h>
#import <OpenGL/gl3ext.h>
#import <QuartzCore/CVDisplayLink.h>
#include <initializer_list>

using namespace vmath;

enum {
  AMC_ATTRIBUTE_POSITION = 0,
  AMC_ATTRIBUTE_NORMAL,
};

typedef enum {
  LIGHTING_NONE = 0,
  LIGHTING_PER_VERTEX = 1,
  LIGHTING_PER_FRAGMENT = 2,
} LightingMode;

struct Light {
  vec4 ambient;
  vec4 diffused;
  vec4 specular;
  vec4 position;
};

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

  // Two shader programs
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
  GLuint pv_laUniform[3];
  GLuint pv_ldUniform[3];
  GLuint pv_lsUniform[3];
  GLuint pv_kaUniform;
  GLuint pv_kdUniform;
  GLuint pv_ksUniform;
  GLuint pv_materialShininessUniform;
  GLuint pv_lightPositionUniform[3];
  GLuint pv_LKeyPressedUniform;

  // Per-Fragment uniform locations
  GLuint pf_modelMatrixUniform;
  GLuint pf_viewMatrixUniform;
  GLuint pf_projectionMatrixUniform;
  GLuint pf_laUniform[3];
  GLuint pf_ldUniform[3];
  GLuint pf_lsUniform[3];
  GLuint pf_kaUniform;
  GLuint pf_kdUniform;
  GLuint pf_ksUniform;
  GLuint pf_materialShininessUniform;
  GLuint pf_lightPositionUniform[3];
  GLuint pf_LKeyPressedUniform;

  mat4 perspectiveProjectionMatrix;

  float sphere_vertices[2883];
  float sphere_normals[2883];
  float sphere_textures[1922];
  unsigned short sphere_elements[5400];
  int gNumVertices;
  int gNumElements;

  // 3 lights: [0]=red/X, [1]=green/Y, [2]=blue/Z
  struct Light light[3];

  // Material
  GLfloat materialAmbient[3];
  GLfloat materialDiffused[3];
  GLfloat materialSpecular[3];
  GLfloat materialShininess;

  // Per-light animation angles
  float lightAngle[3];

  LightingMode lightingMode;
}

- (id)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    [[self window] setContentView:self];

    lightingMode = LIGHTING_NONE;
    gNumVertices = 0;
    gNumElements = 0;

    // Light 0 — Red, moves along X axis
    light[0].ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
    light[0].diffused = vec4(1.0f, 0.0f, 0.0f, 1.0f);
    light[0].specular = vec4(1.0f, 0.0f, 0.0f, 1.0f);
    light[0].position = vec4(0.0f, 0.0f, 0.0f, 1.0f);

    // Light 1 — Green, moves along Y axis
    light[1].ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
    light[1].diffused = vec4(0.0f, 1.0f, 0.0f, 1.0f);
    light[1].specular = vec4(0.0f, 1.0f, 0.0f, 1.0f);
    light[1].position = vec4(0.0f, 0.0f, 0.0f, 1.0f);

    // Light 2 — Blue, moves along Z axis
    light[2].ambient = vec4(0.0f, 0.0f, 0.0f, 1.0f);
    light[2].diffused = vec4(0.0f, 0.0f, 1.0f, 1.0f);
    light[2].specular = vec4(0.0f, 0.0f, 1.0f, 1.0f);
    light[2].position = vec4(0.0f, 0.0f, 0.0f, 1.0f);

    materialAmbient[0] = 0.0f;
    materialAmbient[1] = 0.0f;
    materialAmbient[2] = 0.0f;
    materialDiffused[0] = 1.0f;
    materialDiffused[1] = 1.0f;
    materialDiffused[2] = 1.0f;
    materialSpecular[0] = 1.0f;
    materialSpecular[1] = 1.0f;
    materialSpecular[2] = 1.0f;
    materialShininess = 50.0f;

    lightAngle[0] = 0.0f;
    lightAngle[1] = 0.0f;
    lightAngle[2] = 0.0f;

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
  case 27:
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
    break;
  case ' ':
    lightingMode = LIGHTING_NONE;
    break;
  case 'V':
  case 'v':
    lightingMode = LIGHTING_PER_VERTEX;
    fprintf(gpFile, "Per-Vertex lighting\n");
    break;
  case 'F':
  case 'f':
    lightingMode = LIGHTING_PER_FRAGMENT;
    fprintf(gpFile, "Per-Fragment lighting\n");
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
      "uniform vec3 uLa[3];\n"
      "uniform vec3 uLd[3];\n"
      "uniform vec3 uLs[3];\n"
      "uniform vec3 uKa;\n"
      "uniform vec3 uKd;\n"
      "uniform vec3 uKs;\n"
      "uniform float uMaterialShininess;\n"
      "uniform vec4 uLightPosition[3];\n"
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
      "        vec3 viewerVector      = normalize(-eyeCoords.xyz);\n"
      "        out_phong_ads_light    = vec3(0.0);\n"
      "        for (int i = 0; i < 3; i++) {\n"
      "            vec3 lightDir       = normalize(vec3(uLightPosition[i] - "
      "eyeCoords));\n"
      "            vec3 ambient        = uLa[i] * uKa;\n"
      "            vec3 diffuse        = uLd[i] * uKd * max(dot(lightDir, "
      "transformedNormal), 0.0);\n"
      "            vec3 reflectVec     = reflect(-lightDir, "
      "transformedNormal);\n"
      "            vec3 specular       = uLs[i] * uKs * "
      "pow(max(dot(reflectVec, viewerVector), 0.0), uMaterialShininess);\n"
      "            out_phong_ads_light += ambient + diffuse + specular;\n"
      "        }\n"
      "    } else {\n"
      "        out_phong_ads_light = vec3(1.0);\n"
      "    }\n"
      "}\n";

  const GLchar *pvFragSrc = "#version 410 core\n"
                            "in vec3 out_phong_ads_light;\n"
                            "out vec4 FragColor;\n"
                            "void main(void) {\n"
                            "    FragColor = vec4(out_phong_ads_light, 1.0);\n"
                            "}\n";

  const GLchar *pfVertSrc =
      "#version 410 core\n"
      "in vec4 aPosition;\n"
      "in vec3 aNormal;\n"
      "uniform mat4 uModelMatrix;\n"
      "uniform mat4 uViewMatrix;\n"
      "uniform mat4 uProjectionMatrix;\n"
      "uniform vec4 uLightPosition[3];\n"
      "uniform int uLKeyPress;\n"
      "out vec3 out_viewerVector;\n"
      "out vec3 out_transformedNormal;\n"
      "out vec3 out_lightDirection[3];\n"
      "void main(void) {\n"
      "    gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * "
      "aPosition;\n"
      "    if (uLKeyPress == 1) {\n"
      "        vec4 eyeCoords         = uViewMatrix * uModelMatrix * "
      "aPosition;\n"
      "        mat3 normalMatrix      = mat3(uViewMatrix * uModelMatrix);\n"
      "        out_transformedNormal  = normalMatrix * aNormal;\n"
      "        out_viewerVector       = -eyeCoords.xyz;\n"
      "        for (int i = 0; i < 3; i++)\n"
      "            out_lightDirection[i] = vec3(uLightPosition[i] - "
      "eyeCoords);\n"
      "    } else {\n"
      "        out_transformedNormal = vec3(0.0);\n"
      "        out_viewerVector      = vec3(0.0);\n"
      "        for (int i = 0; i < 3; i++)\n"
      "            out_lightDirection[i] = vec3(0.0);\n"
      "    }\n"
      "}\n";

  const GLchar *pfFragSrc =
      "#version 410 core\n"
      "in vec3 out_lightDirection[3];\n"
      "in vec3 out_transformedNormal;\n"
      "in vec3 out_viewerVector;\n"
      "uniform vec3 uLa[3];\n"
      "uniform vec3 uLd[3];\n"
      "uniform vec3 uLs[3];\n"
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
      "        vec3 viewDir   = normalize(out_viewerVector);\n"
      "        phong_ads_light = vec3(0.0);\n"
      "        for (int i = 0; i < 3; i++) {\n"
      "            vec3 lightDir   = normalize(out_lightDirection[i]);\n"
      "            vec3 ambient    = uLa[i] * uKa;\n"
      "            vec3 diffuse    = uLd[i] * uKd * max(dot(lightDir, norm), "
      "0.0);\n"
      "            vec3 reflectVec = reflect(-lightDir, norm);\n"
      "            vec3 specular   = uLs[i] * uKs * pow(max(dot(reflectVec, "
      "viewDir), 0.0), uMaterialShininess);\n"
      "            phong_ads_light += ambient + diffuse + specular;\n"
      "        }\n"
      "    } else {\n"
      "        phong_ads_light = vec3(1.0);\n"
      "    }\n"
      "    FragColor = vec4(phong_ads_light, 1.0);\n"
      "}\n";

  pvShaderProgram = [self buildProgram:pvVertSrc frag:pvFragSrc label:"PV"];
  pfShaderProgram = [self buildProgram:pfVertSrc frag:pfFragSrc label:"PF"];
  if (!pvShaderProgram || !pfShaderProgram)
    return -1;

  [self fetchUniforms:pvShaderProgram
               uModel:&pv_modelMatrixUniform
                uView:&pv_viewMatrixUniform
                uProj:&pv_projectionMatrixUniform
                  uLa:pv_laUniform
                  uLd:pv_ldUniform
                  uLs:pv_lsUniform
                  uKa:&pv_kaUniform
                  uKd:&pv_kdUniform
                  uKs:&pv_ksUniform
                uShin:&pv_materialShininessUniform
                uLPos:pv_lightPositionUniform
                uLKey:&pv_LKeyPressedUniform];

  [self fetchUniforms:pfShaderProgram
               uModel:&pf_modelMatrixUniform
                uView:&pf_viewMatrixUniform
                uProj:&pf_projectionMatrixUniform
                  uLa:pf_laUniform
                  uLd:pf_ldUniform
                  uLs:pf_lsUniform
                  uKa:&pf_kaUniform
                  uKd:&pf_kdUniform
                  uKs:&pf_ksUniform
                uShin:&pf_materialShininessUniform
                uLPos:pf_lightPositionUniform
                uLKey:&pf_LKeyPressedUniform];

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

  fprintf(gpFile, "Press V=PerVertex | F=PerFragment | Space=Off\n");
  return 0;
}

- (GLuint)buildProgram:(const GLchar *)vertSrc
                  frag:(const GLchar *)fragSrc
                 label:(const char *)label {
  GLuint vs = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vs, 1, &vertSrc, NULL);
  glCompileShader(vs);
  if (![self checkShader:vs label:label stage:"Vertex"]) {
    glDeleteShader(vs);
    return 0;
  }

  GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fs, 1, &fragSrc, NULL);
  glCompileShader(fs);
  if (![self checkShader:fs label:label stage:"Fragment"]) {
    glDeleteShader(vs);
    glDeleteShader(fs);
    return 0;
  }

  GLuint prog = glCreateProgram();
  glAttachShader(prog, vs);
  glAttachShader(prog, fs);
  glBindAttribLocation(prog, AMC_ATTRIBUTE_POSITION, "aPosition");
  glBindAttribLocation(prog, AMC_ATTRIBUTE_NORMAL, "aNormal");
  glLinkProgram(prog);

  if (![self checkProgram:prog label:label]) {
    glDetachShader(prog, vs);
    glDeleteShader(vs);
    glDetachShader(prog, fs);
    glDeleteShader(fs);
    glDeleteProgram(prog);
    return 0;
  }

  glDetachShader(prog, vs);
  glDeleteShader(vs);
  glDetachShader(prog, fs);
  glDeleteShader(fs);
  return prog;
}

- (void)fetchUniforms:(GLuint)prog
               uModel:(GLuint *)uModel
                uView:(GLuint *)uView
                uProj:(GLuint *)uProj
                  uLa:(GLuint *)uLa
                  uLd:(GLuint *)uLd
                  uLs:(GLuint *)uLs
                  uKa:(GLuint *)uKa
                  uKd:(GLuint *)uKd
                  uKs:(GLuint *)uKs
                uShin:(GLuint *)uShin
                uLPos:(GLuint *)uLPos
                uLKey:(GLuint *)uLKey {
  *uModel = glGetUniformLocation(prog, "uModelMatrix");
  *uView = glGetUniformLocation(prog, "uViewMatrix");
  *uProj = glGetUniformLocation(prog, "uProjectionMatrix");
  uLa[0] = glGetUniformLocation(prog, "uLa[0]");
  uLa[1] = glGetUniformLocation(prog, "uLa[1]");
  uLa[2] = glGetUniformLocation(prog, "uLa[2]");
  uLd[0] = glGetUniformLocation(prog, "uLd[0]");
  uLd[1] = glGetUniformLocation(prog, "uLd[1]");
  uLd[2] = glGetUniformLocation(prog, "uLd[2]");
  uLs[0] = glGetUniformLocation(prog, "uLs[0]");
  uLs[1] = glGetUniformLocation(prog, "uLs[1]");
  uLs[2] = glGetUniformLocation(prog, "uLs[2]");
  *uKa = glGetUniformLocation(prog, "uKa");
  *uKd = glGetUniformLocation(prog, "uKd");
  *uKs = glGetUniformLocation(prog, "uKs");
  uLPos[0] = glGetUniformLocation(prog, "uLightPosition[0]");
  uLPos[1] = glGetUniformLocation(prog, "uLightPosition[1]");
  uLPos[2] = glGetUniformLocation(prog, "uLightPosition[2]");
  *uShin = glGetUniformLocation(prog, "uMaterialShininess");
  *uLKey = glGetUniformLocation(prog, "uLKeyPress");
}

- (BOOL)checkShader:(GLuint)shader
              label:(const char *)label
              stage:(const char *)stage {
  GLint status = 0;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    GLint len = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
    if (len > 0) {
      char *log = (char *)malloc(len);
      glGetShaderInfoLog(shader, len, NULL, log);
      fprintf(gpFile, "[%s] %s shader error: %s\n", label, stage, log);
      free(log);
    }
    return NO;
  }
  return YES;
}

- (BOOL)checkProgram:(GLuint)prog label:(const char *)label {
  GLint status = 0;
  glGetProgramiv(prog, GL_LINK_STATUS, &status);
  if (status == GL_FALSE) {
    GLint len = 0;
    glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &len);
    if (len > 0) {
      char *log = (char *)malloc(len);
      glGetProgramInfoLog(prog, len, NULL, log);
      fprintf(gpFile, "[%s] link error: %s\n", label, log);
      free(log);
    }
    return NO;
  }
  return YES;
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

  BOOL lightOn = (lightingMode != LIGHTING_NONE);
  GLuint prog =
      (lightingMode == LIGHTING_PER_VERTEX) ? pvShaderProgram : pfShaderProgram;

  GLuint uModel, uView, uProj, uKa, uKd, uKs, uShin, uLKey;
  GLuint *uLa, *uLd, *uLs, *uLPos;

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

  glUseProgram(prog);

  mat4 modelMatrix = vmath::translate(0.0f, 0.0f, -3.0f);
  mat4 viewMatrix = mat4::identity();

  glUniformMatrix4fv(uModel, 1, GL_FALSE, modelMatrix);
  glUniformMatrix4fv(uView, 1, GL_FALSE, viewMatrix);
  glUniformMatrix4fv(uProj, 1, GL_FALSE, perspectiveProjectionMatrix);

  if (lightOn) {
    for (int i = 0; i < 3; i++) {
      glUniform3fv(uLa[i], 1, light[i].ambient);
      glUniform3fv(uLd[i], 1, light[i].diffused);
      glUniform3fv(uLs[i], 1, light[i].specular);
      glUniform4fv(uLPos[i], 1, light[i].position);
    }
    glUniform3fv(uKa, 1, materialAmbient);
    glUniform3fv(uKd, 1, materialDiffused);
    glUniform3fv(uKs, 1, materialSpecular);
    glUniform1f(uShin, materialShininess);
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
  // Light 0 — orbits the sphere along the X axis (in the YZ plane)
  lightAngle[0] += 1.0f;
  if (lightAngle[0] >= 360.0f)
    lightAngle[0] -= 360.0f;
  light[0].position[0] = 0.0f;
  light[0].position[1] = 2.0f * sinf(vmath::radians(lightAngle[0]));
  light[0].position[2] = 2.0f * cosf(vmath::radians(lightAngle[0]));

  // Light 1 — orbits along the Y axis (in the XZ plane)
  lightAngle[1] += 1.0f;
  if (lightAngle[1] >= 360.0f)
    lightAngle[1] -= 360.0f;
  light[1].position[0] = 2.0f * cosf(vmath::radians(lightAngle[1]));
  light[1].position[1] = 0.0f;
  light[1].position[2] = 2.0f * sinf(vmath::radians(lightAngle[1]));

  // Light 2 — orbits along the Z axis (in the XY plane)
  lightAngle[2] += 1.0f;
  if (lightAngle[2] >= 360.0f)
    lightAngle[2] -= 360.0f;
  light[2].position[0] = 2.0f * cosf(vmath::radians(lightAngle[2]));
  light[2].position[1] = 2.0f * sinf(vmath::radians(lightAngle[2]));
  light[2].position[2] = 0.0f;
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
      GLuint *sh = (GLuint *)malloc(sizeof(GLuint) * count);
      if (sh) {
        glGetAttachedShaders(prog, count, &count, sh);
        for (GLsizei i = 0; i < count; i++) {
          glDetachShader(prog, sh[i]);
          glDeleteShader(sh[i]);
        }
        free(sh);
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