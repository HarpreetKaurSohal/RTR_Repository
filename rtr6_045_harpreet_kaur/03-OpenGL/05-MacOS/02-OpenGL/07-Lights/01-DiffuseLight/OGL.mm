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

  GLuint shaderProgramObject;

  GLuint vao;
  GLuint vbo_position;
  GLuint vbo_normal;

  GLuint modelViewMatrixUniform;
  GLuint projectionMatrixUniform;
  GLuint ldUniform;
  GLuint kdUniform;
  GLuint lightPositionUniform;
  GLuint LKeyPressedUniform;

  mat4 perspectiveProjectionMatrix;
  float gfAngle;
  BOOL bLight;

  GLfloat lightDiffused[3];
  GLfloat materialDiffused[3];
  GLfloat lightPosition[4];
}

- (id)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame];
  if (self) {
    [[self window] setContentView:self];

    bLight = FALSE;
    gfAngle = 0.0f;

    lightDiffused[0] = 1.0f;
    lightDiffused[1] = 1.0f;
    lightDiffused[2] = 1.0f;
    materialDiffused[0] = 1.0f;
    materialDiffused[1] = 1.0f;
    materialDiffused[2] = 1.0f;
    lightPosition[0] = 100.0f;
    lightPosition[1] = 100.0f;
    lightPosition[2] = 100.0f;
    lightPosition[3] = 1.0f;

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
  [self printGLInfo];

  const GLchar *vertSrc =
      "#version 410 core\n"
      "in vec4 aPosition;\n"
      "in vec3 aNormal;\n"
      "uniform mat4 uModelViewMatrix;\n"
      "uniform mat4 uProjectionMatrix;\n"
      "uniform vec3 uLd;\n"
      "uniform vec3 uKd;\n"
      "uniform vec4 uLightPosition;\n"
      "uniform int uLKeyPress;\n"
      "out vec3 out_diffusedLight;\n"
      "void main(void) {\n"
      "    gl_Position = uProjectionMatrix * uModelViewMatrix * aPosition;\n"
      "    if (uLKeyPress == 1) {\n"
      "        vec4 eyeCoords          = uModelViewMatrix * aPosition;\n"
      "        mat3 normalMatrix       = "
      "mat3(transpose(inverse(uModelViewMatrix)));\n"
      "        vec3 transformedNormal  = normalize(normalMatrix * aNormal);\n"
      "        vec3 lightDir           = normalize(vec3(uLightPosition - "
      "eyeCoords));\n"
      "        out_diffusedLight       = uLd * uKd * max(dot(lightDir, "
      "transformedNormal), 0.0);\n"
      "    } else {\n"
      "        out_diffusedLight = vec3(1.0, 1.0, 1.0);\n"
      "    }\n"
      "}\n";

  const GLchar *fragSrc = "#version 410 core\n"
                          "in vec3 out_diffusedLight;\n"
                          "out vec4 FragColor;\n"
                          "void main(void) {\n"
                          "    FragColor = vec4(out_diffusedLight, 1.0);\n"
                          "}\n";

  GLuint vs = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vs, 1, &vertSrc, NULL);
  glCompileShader(vs);
  [self checkShader:vs label:"Vertex"];

  GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fs, 1, &fragSrc, NULL);
  glCompileShader(fs);
  [self checkShader:fs label:"Fragment"];

  shaderProgramObject = glCreateProgram();
  glAttachShader(shaderProgramObject, vs);
  glAttachShader(shaderProgramObject, fs);
  glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_POSITION,
                       "aPosition");
  glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_NORMAL, "aNormal");
  glLinkProgram(shaderProgramObject);
  [self checkProgram:shaderProgramObject];

  glDetachShader(shaderProgramObject, vs);
  glDeleteShader(vs);
  glDetachShader(shaderProgramObject, fs);
  glDeleteShader(fs);

  modelViewMatrixUniform =
      glGetUniformLocation(shaderProgramObject, "uModelViewMatrix");
  projectionMatrixUniform =
      glGetUniformLocation(shaderProgramObject, "uProjectionMatrix");
  ldUniform = glGetUniformLocation(shaderProgramObject, "uLd");
  kdUniform = glGetUniformLocation(shaderProgramObject, "uKd");
  lightPositionUniform =
      glGetUniformLocation(shaderProgramObject, "uLightPosition");
  LKeyPressedUniform = glGetUniformLocation(shaderProgramObject, "uLKeyPress");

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
      1.0f,
      1.0f,
      -1.0f,
      -1.0f,
      1.0f,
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
      1.0f,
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

  const GLfloat cube_normal[] = {
      // front
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      // right
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      // back
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      // left
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      // top
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
      // bottom
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
      0.0f,
      -1.0f,
      0.0f,
  };

  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  glGenBuffers(1, &vbo_position);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_position);
  glBufferData(GL_ARRAY_BUFFER, sizeof(cube_position), cube_position,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glGenBuffers(1, &vbo_normal);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_normal);
  glBufferData(GL_ARRAY_BUFFER, sizeof(cube_normal), cube_normal,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glBindVertexArray(0);

  glClearDepth(1.0f);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

  perspectiveProjectionMatrix = mat4::identity();

  return 0;
}

- (void)checkShader:(GLuint)shader label:(const char *)label {
  GLint status = 0;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    GLint len = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
    if (len > 0) {
      char *log = (char *)malloc(len);
      glGetShaderInfoLog(shader, len, NULL, log);
      fprintf(gpFile, "%s shader compile error: %s\n", label, log);
      free(log);
    }
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }
}

- (void)checkProgram:(GLuint)prog {
  GLint status = 0;
  glGetProgramiv(prog, GL_LINK_STATUS, &status);
  if (status == GL_FALSE) {
    GLint len = 0;
    glGetProgramiv(prog, GL_INFO_LOG_LENGTH, &len);
    if (len > 0) {
      char *log = (char *)malloc(len);
      glGetProgramInfoLog(prog, len, NULL, log);
      fprintf(gpFile, "Program link error: %s\n", log);
      free(log);
    }
    [self uninitialize];
    [self release];
    [NSApp terminate:self];
  }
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

  glUseProgram(shaderProgramObject);

  mat4 modelViewMatrix = vmath::translate(0.0f, 0.0f, -6.0f) *
                         vmath::rotate(gfAngle, 1.0f, 0.0f, 0.0f) *
                         vmath::rotate(gfAngle, 0.0f, 1.0f, 0.0f);

  glUniformMatrix4fv(modelViewMatrixUniform, 1, GL_FALSE, modelViewMatrix);
  glUniformMatrix4fv(projectionMatrixUniform, 1, GL_FALSE,
                     perspectiveProjectionMatrix);

  if (bLight == TRUE) {
    glUniform3fv(ldUniform, 1, lightDiffused);
    glUniform3fv(kdUniform, 1, materialDiffused);
    glUniform4fv(lightPositionUniform, 1, lightPosition);
    glUniform1i(LKeyPressedUniform, 1);
  } else {
    glUniform1i(LKeyPressedUniform, 0);
  }

  glBindVertexArray(vao);
  glDrawArrays(GL_TRIANGLES, 0, 36);
  glBindVertexArray(0);

  glUseProgram(0);
}

- (void)myUpdate {
  gfAngle += 1.0f;
  if (gfAngle >= 360.0f)
    gfAngle -= 360.0f;
}

- (void)uninitialize {
  if (vao) {
    glDeleteVertexArrays(1, &vao);
    vao = 0;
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
    GLsizei count = 0;
    glGetAttachedShaders(shaderProgramObject, 0, &count, NULL);
    if (count > 0) {
      GLuint *shaders = (GLuint *)malloc(sizeof(GLuint) * count);
      if (shaders) {
        glGetAttachedShaders(shaderProgramObject, count, &count, shaders);
        for (GLsizei i = 0; i < count; i++) {
          glDetachShader(shaderProgramObject, shaders[i]);
          glDeleteShader(shaders[i]);
        }
        free(shaders);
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