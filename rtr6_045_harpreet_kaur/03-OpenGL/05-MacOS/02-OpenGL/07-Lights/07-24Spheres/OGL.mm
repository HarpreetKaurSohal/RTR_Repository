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

struct Light {
  vec4 ambient;
  vec4 diffused;
  vec4 specular;
  vec4 position;
};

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

  GLuint shaderProgramObject_pv;
  GLuint shaderProgramObject_pf;

  float sphere_vertices[2883];
  float sphere_normals[2883];
  float sphere_textures[1922];
  unsigned short sphere_elements[5400];
  int gNumVertices;
  int gNumElements;

  GLuint vao[24];
  GLuint vbo_position[24];
  GLuint vbo_normal[24];
  GLuint vbo_element[24];

  GLuint modelMatrixUniform;
  GLuint viewMatrixUniform;
  GLuint projectionMatrixUniform;

  mat4 perspectiveProjectionMatrix;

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
  GLuint pv_pfToggle;

  struct Light light;

  GLfloat materialAmbient[24][4];
  GLfloat materialDiffused[24][4];
  GLfloat materialSpecular[24][4];
  GLfloat materialShininess[24];
  GLfloat sphereTranslations[24][3];

  GLfloat hk_angleForXRotation;
  GLfloat hk_angleForYRotation;
  GLfloat hk_angleForZRotation;
  GLint hk_keyPressed;
}

- (id)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    [[self window] setContentView:self];

    bLight = FALSE;
    pv_pfToggle = 0;
    hk_keyPressed = -1;
    hk_angleForXRotation = 0.0f;
    hk_angleForYRotation = 0.0f;
    hk_angleForZRotation = 0.0f;

    GLfloat matAmb[24][4] = {{0.0215f, 0.1745f, 0.0215f, 1.0f},
                             {0.135f, 0.2225f, 0.1575f, 1.0f},
                             {0.05375f, 0.05f, 0.06625f, 1.0f},
                             {0.25f, 0.20725f, 0.20725f, 1.0f},
                             {0.1745f, 0.01175f, 0.01175f, 1.0f},
                             {0.1f, 0.18725f, 0.1745f, 1.0f},
                             {0.329412f, 0.223529f, 0.027451f, 1.0f},
                             {0.2125f, 0.1275f, 0.054f, 1.0f},
                             {0.25f, 0.25f, 0.25f, 1.0f},
                             {0.19125f, 0.0735f, 0.0225f, 1.0f},
                             {0.24725f, 0.1995f, 0.0745f, 1.0f},
                             {0.19225f, 0.19225f, 0.19225f, 1.0f},
                             {0.0f, 0.0f, 0.0f, 1.0f},
                             {0.0f, 0.1f, 0.06f, 1.0f},
                             {0.0f, 0.0f, 0.0f, 1.0f},
                             {0.0f, 0.0f, 0.0f, 1.0f},
                             {0.0f, 0.0f, 0.0f, 1.0f},
                             {0.0f, 0.0f, 0.0f, 1.0f},
                             {0.02f, 0.02f, 0.02f, 1.0f},
                             {0.0f, 0.05f, 0.05f, 1.0f},
                             {0.0f, 0.05f, 0.0f, 1.0f},
                             {0.05f, 0.0f, 0.0f, 1.0f},
                             {0.05f, 0.05f, 0.05f, 1.0f},
                             {0.05f, 0.05f, 0.0f, 1.0f}};
    memcpy(materialAmbient, matAmb, sizeof(matAmb));

    GLfloat matDiff[24][4] = {{0.07568f, 0.61424f, 0.07568f, 1.0f},
                              {0.54f, 0.89f, 0.63f, 1.0f},
                              {0.18275f, 0.17f, 0.22525f, 1.0f},
                              {1.0f, 0.829f, 0.829f, 1.0f},
                              {0.61424f, 0.04136f, 0.04136f, 1.0f},
                              {0.396f, 0.74151f, 0.69102f, 1.0f},
                              {0.780392f, 0.568627f, 0.113725f, 1.0f},
                              {0.714f, 0.4284f, 0.18144f, 1.0f},
                              {0.4f, 0.4f, 0.4f, 1.0f},
                              {0.7038f, 0.27048f, 0.0828f, 1.0f},
                              {0.75164f, 0.60648f, 0.22648f, 1.0f},
                              {0.50754f, 0.50754f, 0.50754f, 1.0f},
                              {0.01f, 0.01f, 0.01f, 1.0f},
                              {0.0f, 0.50980392f, 0.50980392f, 1.0f},
                              {0.1f, 0.35f, 0.1f, 1.0f},
                              {0.5f, 0.0f, 0.0f, 1.0f},
                              {0.55f, 0.55f, 0.55f, 1.0f},
                              {0.5f, 0.5f, 0.0f, 1.0f},
                              {0.01f, 0.01f, 0.01f, 1.0f},
                              {0.4f, 0.5f, 0.5f, 1.0f},
                              {0.4f, 0.5f, 0.4f, 1.0f},
                              {0.5f, 0.4f, 0.4f, 1.0f},
                              {0.5f, 0.5f, 0.5f, 1.0f},
                              {0.5f, 0.5f, 0.4f, 1.0f}};
    memcpy(materialDiffused, matDiff, sizeof(matDiff));

    GLfloat matSpec[24][4] = {{0.633f, 0.727811f, 0.633f, 1.0f},
                              {0.316228f, 0.316228f, 0.316228f, 1.0f},
                              {0.332741f, 0.328634f, 0.346435f, 1.0f},
                              {0.296648f, 0.296648f, 0.296648f, 1.0f},
                              {0.727811f, 0.626959f, 0.626959f, 1.0f},
                              {0.297254f, 0.30829f, 0.306678f, 1.0f},
                              {0.992157f, 0.941176f, 0.807843f, 1.0f},
                              {0.393548f, 0.271906f, 0.166721f, 1.0f},
                              {0.774597f, 0.774597f, 0.774597f, 1.0f},
                              {0.256777f, 0.137622f, 0.086014f, 1.0f},
                              {0.628281f, 0.555802f, 0.366065f, 1.0f},
                              {0.508273f, 0.508273f, 0.508273f, 1.0f},
                              {0.50f, 0.50f, 0.50f, 1.0f},
                              {0.50196078f, 0.50196078f, 0.50196078f, 1.0f},
                              {0.45f, 0.55f, 0.45f, 1.0f},
                              {0.7f, 0.6f, 0.6f, 1.0f},
                              {0.70f, 0.70f, 0.70f, 1.0f},
                              {0.60f, 0.60f, 0.50f, 1.0f},
                              {0.4f, 0.4f, 0.4f, 1.0f},
                              {0.04f, 0.7f, 0.7f, 1.0f},
                              {0.04f, 0.7f, 0.04f, 1.0f},
                              {0.7f, 0.04f, 0.04f, 1.0f},
                              {0.7f, 0.7f, 0.7f, 1.0f},
                              {0.7f, 0.7f, 0.04f, 1.0f}};
    memcpy(materialSpecular, matSpec, sizeof(matSpec));

    GLfloat matShin[24] = {
        0.6f * 128,      0.1f * 128,      0.3f * 128,        0.088f * 128,
        0.6f * 128,      0.1f * 128,      0.21794872f * 128, 0.2f * 128,
        0.6f * 128,      0.1f * 128,      0.4f * 128,        0.4f * 128,
        0.25f * 128,     0.25f * 128,     0.25f * 128,       0.25f * 128,
        0.25f * 128,     0.25f * 128,     0.078125f * 128,   0.078125f * 128,
        0.078125f * 128, 0.078125f * 128, 0.078125f * 128,   0.078125f * 128};
    memcpy(materialShininess, matShin, sizeof(matShin));

    GLfloat sphTrans[24][3] = {
        {-2.5f, 2.5f, -10.0f},  {-2.5f, 1.5f, -10.0f},  {-2.5f, 0.5f, -10.0f},
        {-2.5f, -0.5f, -10.0f}, {-2.5f, -1.5f, -10.0f}, {-2.5f, -2.5f, -10.0f},
        {-0.8f, 2.5f, -10.0f},  {-0.8f, 1.5f, -10.0f},  {-0.8f, 0.5f, -10.0f},
        {-0.8f, -0.5f, -10.0f}, {-0.8f, -1.5f, -10.0f}, {-0.8f, -2.5f, -10.0f},
        {0.8f, 2.5f, -10.0f},   {0.8f, 1.5f, -10.0f},   {0.8f, 0.5f, -10.0f},
        {0.8f, -0.5f, -10.0f},  {0.8f, -1.5f, -10.0f},  {0.8f, -2.5f, -10.0f},
        {2.5f, 2.5f, -10.0f},   {2.5f, 1.5f, -10.0f},   {2.5f, 0.5f, -10.0f},
        {2.5f, -0.5f, -10.0f},  {2.5f, -1.5f, -10.0f},  {2.5f, -2.5f, -10.0f}};
    memcpy(sphereTranslations, sphTrans, sizeof(sphTrans));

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
  case 'Q':
  case 'q':
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
    break;
  case 'f':
    pv_pfToggle = 1;
    break;
  case 'F':
    [[self window] toggleFullScreen:self];
    break;
  case 'v':
  case 'V':
    pv_pfToggle = 0;
    break;
  case 'l':
  case 'L':
    bLight = !bLight;
    break;
  case 'x':
  case 'X':
    hk_keyPressed = 1;
    hk_angleForXRotation = 0.0f;
    break;
  case 'y':
  case 'Y':
    hk_keyPressed = 2;
    hk_angleForYRotation = 0.0f;
    break;
  case 'z':
  case 'Z':
    hk_keyPressed = 3;
    hk_angleForZRotation = 0.0f;
    break;
  default:
    break;
  }
}

- (void)mouseDown:(NSEvent *)event {
}

- (int)initialize {
  fprintf(gpFile, "OpenGL Info\n");
  fprintf(gpFile, "OpenGL Vendor:   %s\n", glGetString(GL_VENDOR));
  fprintf(gpFile, "OpenGL Renderer: %s\n", glGetString(GL_RENDERER));
  fprintf(gpFile, "OpenGL Version:  %s\n", glGetString(GL_VERSION));
  fprintf(gpFile, "GLSL Version:    %s\n",
          glGetString(GL_SHADING_LANGUAGE_VERSION));

  // ************* Per Vertex Shader *************
  const GLchar *vertexShaderSourceCode_pv =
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
      "vec3 viewerVector = normalize(-eyeCoordinates.xyz);\n"
      "vec3 lightDirection;\n"
      "vec3 ambientLight;\n"
      "vec3 diffusedLight;\n"
      "vec3 reflectionVector;\n"
      "vec3 specularLight;\n"
      "out_phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n"
      "lightDirection = normalize(vec3(uLightPosition - eyeCoordinates));\n"
      "ambientLight = uLa*uKa;\n"
      "diffusedLight = uLd*uKd*max(dot(lightDirection, transformedNormal), "
      "0.0f);\n"
      "reflectionVector = reflect(-lightDirection, transformedNormal);\n"
      "specularLight = uLs*uKs*pow(max(dot(reflectionVector, viewerVector), "
      "0.0f), uMaterialShininess);\n"
      "out_phong_ads_light = out_phong_ads_light + ambientLight + "
      "diffusedLight + specularLight;\n"
      "} else {\n"
      "out_phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n"
      "}\n"
      "}\n";

  GLuint vertexShaderObject_pv = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShaderObject_pv, 1,
                 (const GLchar **)&vertexShaderSourceCode_pv, NULL);
  glCompileShader(vertexShaderObject_pv);

  GLint status;
  glGetShaderiv(vertexShaderObject_pv, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }

  const GLchar *fragmentShaderSourceCode_pv =
      "#version 410 core\n"
      "in vec3 out_phong_ads_light;\n"
      "out vec4 FragColor;\n"
      "void main(void)\n"
      "{\n"
      "FragColor = vec4(out_phong_ads_light, 1.0f);\n"
      "}\n";

  GLuint fragmentShaderObject_pv = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShaderObject_pv, 1,
                 (const GLchar **)&fragmentShaderSourceCode_pv, NULL);
  glCompileShader(fragmentShaderObject_pv);

  glGetShaderiv(fragmentShaderObject_pv, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }

  shaderProgramObject_pv = glCreateProgram();
  glAttachShader(shaderProgramObject_pv, vertexShaderObject_pv);
  glAttachShader(shaderProgramObject_pv, fragmentShaderObject_pv);
  glBindAttribLocation(shaderProgramObject_pv, AMC_ATTRIBUTE_POSITION,
                       "aPosition");
  glBindAttribLocation(shaderProgramObject_pv, AMC_ATTRIBUTE_NORMAL, "aNormal");
  glLinkProgram(shaderProgramObject_pv);
  glGetProgramiv(shaderProgramObject_pv, GL_LINK_STATUS, &status);
  if (status == GL_FALSE) {
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }

  // ************* Per Fragment Shader *************
  const GLchar *vertexShaderSourceCode_pf =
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
      "out_viewerVector = -eyeCoordinates.xyz;\n"
      "out_lightDirection = vec3(uLightPosition - eyeCoordinates);\n"
      "}\n"
      "}\n";

  GLuint vertexShaderObject_pf = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShaderObject_pf, 1,
                 (const GLchar **)&vertexShaderSourceCode_pf, NULL);
  glCompileShader(vertexShaderObject_pf);

  glGetShaderiv(vertexShaderObject_pf, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }

  const GLchar *fragmentShaderSourceCode_pf =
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
      "void main(void)\n"
      "{\n"
      "if(uLKeyPress == 1)\n"
      "{\n"
      "vec3 normalisedTransformedNormals = normalize(out_transformedNormal);\n"
      "vec3 normalisedViewerVector = normalize(out_viewerVector);\n"
      "vec3 ambientLight;\n"
      "vec3 diffusedLight;\n"
      "vec3 reflectionVector;\n"
      "vec3 specularLight;\n"
      "vec3 normalisedLightDirection;\n"
      "phong_ads_light = vec3(0.0f, 0.0f, 0.0f);\n"
      "normalisedLightDirection = normalize(out_lightDirection);\n"
      "ambientLight = uLa*uKa;\n"
      "diffusedLight = uLd*uKd*max(dot(normalisedLightDirection, "
      "normalisedTransformedNormals), 0.0f);\n"
      "reflectionVector = reflect(-normalisedLightDirection, "
      "normalisedTransformedNormals);\n"
      "specularLight = uLs*uKs*pow(max(dot(reflectionVector, "
      "normalisedViewerVector), 0.0f), uMaterialShininess);\n"
      "phong_ads_light = phong_ads_light + ambientLight + diffusedLight + "
      "specularLight;\n"
      "} else {\n"
      "phong_ads_light = vec3(1.0f, 1.0f, 1.0f);\n"
      "}\n"
      "FragColor = vec4(phong_ads_light, 1.0f);\n"
      "}\n";

  GLuint fragmentShaderObject_pf = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShaderObject_pf, 1,
                 (const GLchar **)&fragmentShaderSourceCode_pf, NULL);
  glCompileShader(fragmentShaderObject_pf);

  glGetShaderiv(fragmentShaderObject_pf, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }

  shaderProgramObject_pf = glCreateProgram();
  glAttachShader(shaderProgramObject_pf, vertexShaderObject_pf);
  glAttachShader(shaderProgramObject_pf, fragmentShaderObject_pf);
  glBindAttribLocation(shaderProgramObject_pf, AMC_ATTRIBUTE_POSITION,
                       "aPosition");
  glBindAttribLocation(shaderProgramObject_pf, AMC_ATTRIBUTE_NORMAL, "aNormal");
  glLinkProgram(shaderProgramObject_pf);

  glGetProgramiv(shaderProgramObject_pf, GL_LINK_STATUS, &status);
  if (status == GL_FALSE) {
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }

  // Init Uniforms
  // Let's defer uniformly query until the rendering step since we have 2
  // program objects! Or we will just fetch them before rendering.

  getSphereVertexData(sphere_vertices, sphere_normals, sphere_textures,
                      sphere_elements);
  gNumVertices = getNumberOfSphereVertices();
  gNumElements = getNumberOfSphereElements();

  for (int i = 0; i < 24; i++) {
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

    glGenBuffers(1, &vbo_normal[i]);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_normal[i]);
    glBufferData(GL_ARRAY_BUFFER, sizeof(sphere_normals), sphere_normals,
                 GL_STATIC_DRAW);
    glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
    glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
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

  glClearColor(0.5f, 0.5f, 0.5f, 1.0f);

  perspectiveProjectionMatrix = vmath::mat4::identity();

  light.ambient = vmath::vec4(0.0f, 0.0f, 0.0f, 1.0f);
  light.diffused = vmath::vec4(1.0f, 1.0f, 1.0f, 1.0f);
  light.specular = vmath::vec4(1.0f, 1.0f, 1.0f, 1.0f);
  light.position = vmath::vec4(0.0f, 0.0f, -5.0f, 1.0f);

  return 0;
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

  GLuint currentShaderProgramObject = 0;
  if (pv_pfToggle == 0) {
    currentShaderProgramObject = shaderProgramObject_pv;
  } else {
    currentShaderProgramObject = shaderProgramObject_pf;
  }
  glUseProgram(currentShaderProgramObject);

  modelMatrixUniform =
      glGetUniformLocation(currentShaderProgramObject, "uModelMatrix");
  viewMatrixUniform =
      glGetUniformLocation(currentShaderProgramObject, "uViewMatrix");
  projectionMatrixUniform =
      glGetUniformLocation(currentShaderProgramObject, "uProjectionMatrix");
  laUniform = glGetUniformLocation(currentShaderProgramObject, "uLa");
  ldUniform = glGetUniformLocation(currentShaderProgramObject, "uLd");
  lsUniform = glGetUniformLocation(currentShaderProgramObject, "uLs");
  kaUniform = glGetUniformLocation(currentShaderProgramObject, "uKa");
  kdUniform = glGetUniformLocation(currentShaderProgramObject, "uKd");
  ksUniform = glGetUniformLocation(currentShaderProgramObject, "uKs");
  materialShininessUniform =
      glGetUniformLocation(currentShaderProgramObject, "uMaterialShininess");
  lightPositionUniform =
      glGetUniformLocation(currentShaderProgramObject, "uLightPosition");
  LKeyPressedUniform =
      glGetUniformLocation(currentShaderProgramObject, "uLKeyPress");

  vmath::mat4 modelMatrix = vmath::mat4::identity();
  vmath::mat4 viewMatrix = vmath::mat4::identity();
  vmath::mat4 translationMatrix = vmath::mat4::identity();
  vmath::mat4 rotationMatrixLight = vmath::mat4::identity();

  float lightRadius = 10.0f;

  for (int i = 0; i < 24; i++) {
    translationMatrix =
        vmath::translate(sphereTranslations[i][0], sphereTranslations[i][1],
                         sphereTranslations[i][2]);
    modelMatrix = translationMatrix * vmath::scale(0.4f, 0.4f, 0.4f);

    glUniformMatrix4fv(modelMatrixUniform, 1, GL_FALSE, modelMatrix);
    glUniformMatrix4fv(viewMatrixUniform, 1, GL_FALSE, viewMatrix);
    glUniformMatrix4fv(projectionMatrixUniform, 1, GL_FALSE,
                       perspectiveProjectionMatrix);

    if (hk_keyPressed == 1) {
      rotationMatrixLight =
          vmath::rotate(hk_angleForXRotation, 1.0f, 0.0f, 0.0f);
      vmath::vec4 light1InitialPos = vmath::vec4(0.0f, 0.0f, lightRadius, 1.0f);
      vmath::vec4 light1FinalPos =
          vmath::vec4(light1InitialPos * rotationMatrixLight);
      light.position[0] = light1FinalPos[0];
      light.position[1] = light1FinalPos[1];
      light.position[2] = light1FinalPos[2];
      light.position[3] = 1.0f;
    } else if (hk_keyPressed == 2) {
      rotationMatrixLight =
          vmath::rotate(hk_angleForYRotation, 0.0f, 1.0f, 0.0f);
      vmath::vec4 light1InitialPos = vmath::vec4(lightRadius, 0.0f, 0.0f, 1.0f);
      vmath::vec4 light1FinalPos =
          vmath::vec4(light1InitialPos * rotationMatrixLight);
      light.position[0] = light1FinalPos[0];
      light.position[1] = light1FinalPos[1];
      light.position[2] = light1FinalPos[2];
      light.position[3] = 1.0f;
    } else if (hk_keyPressed == 3) {
      rotationMatrixLight =
          vmath::rotate(hk_angleForZRotation, 0.0f, 0.0f, 1.0f);
      vmath::vec4 light1InitialPos = vmath::vec4(0.0f, lightRadius, 0.0f, 1.0f);
      vmath::vec4 light1FinalPos =
          vmath::vec4(light1InitialPos * rotationMatrixLight);
      light.position[0] = light1FinalPos[0];
      light.position[1] = light1FinalPos[1];
      light.position[2] = light1FinalPos[2];
      light.position[3] = 1.0f;
    }

    if (bLight == TRUE) {
      glUniform3fv(laUniform, 1, light.ambient);
      glUniform3fv(ldUniform, 1, light.diffused);
      glUniform3fv(lsUniform, 1, light.specular);
      glUniform3fv(kaUniform, 1, materialAmbient[i]);
      glUniform3fv(kdUniform, 1, materialDiffused[i]);
      glUniform3fv(ksUniform, 1, materialSpecular[i]);
      glUniform1f(materialShininessUniform, materialShininess[i]);
      glUniform4fv(lightPositionUniform, 1, light.position);
      glUniform1i(LKeyPressedUniform, 1);
    } else {
      glUniform1i(LKeyPressedUniform, 0);
    }

    glBindVertexArray(vao[i]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element[i]);
    glDrawElements(GL_TRIANGLES, gNumElements, GL_UNSIGNED_SHORT, 0);
    glBindVertexArray(0);
  }

  glUseProgram(0);
}

- (void)myUpdate {
  if (bLight) {
    if (hk_keyPressed == 1)
      hk_angleForXRotation += 0.5f;
    else if (hk_keyPressed == 2)
      hk_angleForYRotation += 0.5f;
    else if (hk_keyPressed == 3)
      hk_angleForZRotation += 0.5f;

    if (hk_angleForXRotation >= 360.0f)
      hk_angleForXRotation -= 360.0f;
    if (hk_angleForYRotation >= 360.0f)
      hk_angleForYRotation -= 360.0f;
    if (hk_angleForZRotation >= 360.0f)
      hk_angleForZRotation -= 360.0f;
  }
}

- (void)uninitialize {
  for (int i = 0; i < 24; i++) {
    if (vao[i]) {
      glDeleteVertexArrays(1, &vao[i]);
      vao[i] = 0;
    }
    if (vbo_element[i]) {
      glDeleteBuffers(1, &vbo_element[i]);
      vbo_element[i] = 0;
    }
    if (vbo_normal[i]) {
      glDeleteBuffers(1, &vbo_normal[i]);
      vbo_normal[i] = 0;
    }
    if (vbo_position[i]) {
      glDeleteBuffers(1, &vbo_position[i]);
      vbo_position[i] = 0;
    }
  }

  if (shaderProgramObject_pv) {
    glUseProgram(shaderProgramObject_pv);
    GLsizei shaderCount;
    glGetAttachedShaders(shaderProgramObject_pv, 0, &shaderCount, NULL);
    if (shaderCount > 0) {
      GLuint *pShaders = (GLuint *)malloc(sizeof(GLuint) * shaderCount);
      if (pShaders) {
        glGetAttachedShaders(shaderProgramObject_pv, shaderCount, &shaderCount,
                             pShaders);
        for (GLsizei i = 0; i < shaderCount; i++) {
          glDetachShader(shaderProgramObject_pv, pShaders[i]);
          glDeleteShader(pShaders[i]);
        }
        free(pShaders);
      }
    }
    glDeleteProgram(shaderProgramObject_pv);
    shaderProgramObject_pv = 0;
  }

  if (shaderProgramObject_pf) {
    glUseProgram(shaderProgramObject_pf);
    GLsizei shaderCount;
    glGetAttachedShaders(shaderProgramObject_pf, 0, &shaderCount, NULL);
    if (shaderCount > 0) {
      GLuint *pShaders = (GLuint *)malloc(sizeof(GLuint) * shaderCount);
      if (pShaders) {
        glGetAttachedShaders(shaderProgramObject_pf, shaderCount, &shaderCount,
                             pShaders);
        for (GLsizei i = 0; i < shaderCount; i++) {
          glDetachShader(shaderProgramObject_pf, pShaders[i]);
          glDeleteShader(pShaders[i]);
        }
        free(pShaders);
      }
    }
    glDeleteProgram(shaderProgramObject_pf);
    shaderProgramObject_pf = 0;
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
