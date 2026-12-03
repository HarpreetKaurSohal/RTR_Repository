#include <AppKit/AppKit.h>
#import <Cocoa/Cocoa.h>
#include <CoreGraphics/CGImage.h>
#import <Foundation/Foundation.h>

#import "vmath.h"
#import <OpenGL/gl3.h>
#import <OpenGL/gl3ext.h>
#import <QuartzCore/CVDisplayLink.h>

enum {
  AMC_ATTRIBUTE_POSITION = 0,
  AMC_ATTRIBUTE_COLOR,
  AMC_ATTRIBUTE_NORMAL,
  AMC_ATTRIBUTE_TEXCOORD
};

// Global variables
FILE *gpFile = nil;
GLuint texture_smiley = 0;
GLuint textureSamplerUniform = 0;

@class GLView;

CVReturn myDisplayLinkCallback(CVDisplayLinkRef displayLink,
                               const CVTimeStamp *now,
                               const CVTimeStamp *outputTime,
                               CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
                               void *displayLinkContext);

// ─────────────────────────────────────────────
#pragma mark - AppDelegate Interface
// ─────────────────────────────────────────────
@interface AppDelegate : NSObject <NSApplicationDelegate, NSWindowDelegate> {
  NSWindow *window;
  GLView *glView;
}
@end

// ─────────────────────────────────────────────
#pragma mark - GLView Interface
// ─────────────────────────────────────────────
@interface GLView : NSOpenGLView {
@private
  CVDisplayLinkRef displayLink;

  GLuint gVertexShaderObject;
  GLuint gFragmentShaderObject;
  GLuint gShaderProgramObject;

  GLuint gVao;
  GLuint gVbo_position;
  GLuint gVbo_texcoord;
  GLuint gMvpUniform;

  mat4 gPerspectiveProjectionMatrix;
}
- (CVReturn)getFrameForTime:(CVTimeStamp)time;
- (void)drawView;
- (void)uninitialize;
@end

// ─────────────────────────────────────────────
#pragma mark - main
// ─────────────────────────────────────────────
int main(int argc, const char *argv[]) {
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
  NSApp = [NSApplication sharedApplication];
  [NSApp setDelegate:[[AppDelegate alloc] init]];
  [NSApp run];
  [pool release];
  return 0;
}

// ─────────────────────────────────────────────
#pragma mark - AppDelegate Implementation
// ─────────────────────────────────────────────
@implementation AppDelegate

- (void)applicationDidFinishLaunching:(NSNotification *)notification {
  // Set up log file next to the .app bundle
  NSString *appDirPath = [[NSBundle mainBundle] bundlePath];
  NSString *parentDirPath = [appDirPath stringByDeletingLastPathComponent];
  NSString *logFilePath =
      [NSString stringWithFormat:@"%@/log.txt", parentDirPath];

  gpFile = fopen([logFilePath cStringUsingEncoding:NSASCIIStringEncoding], "w");
  if (gpFile == NULL) {
    NSAlert *alert = [[NSAlert alloc] init];
    [alert setAlertStyle:NSAlertStyleCritical];
    [alert setMessageText:@"Failed to create log file. Exiting."];
    [alert addButtonWithTitle:@"OK"];
    [alert runModal];
    [alert release];
    [NSApp terminate:self];
    return;
  }
  fprintf(gpFile, "Program started successfully\n");

  // Create window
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

  // Create and attach GLView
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

- (BOOL)windowShouldClose:(NSWindow *)sender {
  [glView uninitialize];
  [NSApp terminate:self];
  return YES;
}

- (void)dealloc {
  [glView release];
  [window release];
  [super dealloc];
}

@end

// ─────────────────────────────────────────────
#pragma mark - DisplayLink Callback
// ─────────────────────────────────────────────
CVReturn myDisplayLinkCallback(CVDisplayLinkRef displayLink,
                               const CVTimeStamp *now,
                               const CVTimeStamp *outputTime,
                               CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
                               void *displayLinkContext) {
  return [(GLView *)displayLinkContext getFrameForTime:*outputTime];
}

// ─────────────────────────────────────────────
#pragma mark - GLView Implementation
// ─────────────────────────────────────────────
@implementation GLView

- (id)initWithFrame:(NSRect)frame {
  // Build pixel format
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

  NSOpenGLPixelFormat *pixelFormat =
      [[[NSOpenGLPixelFormat alloc] initWithAttributes:attributes] autorelease];
  if (pixelFormat == nil) {
    fprintf(gpFile, "ERROR: Could not create pixel format.\n");
    return nil;
  }

  NSOpenGLContext *glContext =
      [[[NSOpenGLContext alloc] initWithFormat:pixelFormat
                                  shareContext:nil] autorelease];
  if (glContext == nil) {
    fprintf(gpFile, "ERROR: Could not create OpenGL context.\n");
    return nil;
  }

  // Init super with the resolved pixel format
  self = [super initWithFrame:frame pixelFormat:pixelFormat];
  if (self == nil) {
    fprintf(gpFile, "ERROR: NSOpenGLView initWithFrame failed.\n");
    return nil;
  }

  [self setOpenGLContext:glContext];
  [self setWantsLayer:YES];
  [[self layer] setBackgroundColor:[[NSColor blackColor] CGColor]];

  return self;
}

- (void)prepareOpenGL {
  [super prepareOpenGL];
  [[self openGLContext] makeCurrentContext];

  // Enable vsync
  GLint swapInterval = 1;
  [[self openGLContext] setValues:&swapInterval
                     forParameter:NSOpenGLCPSwapInterval];

  [self initialize];

  // Start display link
  CVDisplayLinkCreateWithActiveCGDisplays(&displayLink);
  CVDisplayLinkSetOutputCallback(displayLink, myDisplayLinkCallback,
                                 (__bridge void *)self);
  CVDisplayLinkSetCurrentCGDisplayFromOpenGLContext(
      displayLink, [[self openGLContext] CGLContextObj],
      [[self pixelFormat] CGLPixelFormatObj]);
  CVDisplayLinkStart(displayLink);
}

- (void)reshape {
  [super reshape];
  CGLLockContext([[self openGLContext] CGLContextObj]);

  NSRect rect = [self bounds];
  GLsizei w = (GLsizei)rect.size.width;
  GLsizei h = (GLsizei)(rect.size.height > 0 ? rect.size.height : 1);
  [self resize:w:h];

  CGLUnlockContext([[self openGLContext] CGLContextObj]);
}

- (void)drawRect:(NSRect)dirtyRect {
  [self drawView];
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

  [self myDisplay];
  [self myUpdate];

  CGLFlushDrawable([[self openGLContext] CGLContextObj]);
  CGLUnlockContext([[self openGLContext] CGLContextObj]);
}

// ── Responder chain ──────────────────────────
- (BOOL)acceptsFirstResponder {
  return YES;
}

- (void)keyDown:(NSEvent *)event {
  int key = (int)[[event characters] characterAtIndex:0];
  switch (key) {
  case 27: // Escape
    [self uninitialize];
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

// ── OpenGL initialisation ────────────────────
- (void)initialize {
  [self printGLInfo];

  // ── Vertex Shader ──────────────────────────
  const GLchar *vertSrc = "#version 410 core\n"
                          "in vec4 vPosition;\n"
                          "in vec2 vTexCoord;\n"
                          "out vec2 out_texcoord;\n"
                          "uniform mat4 u_mvp_matrix;\n"
                          "void main(void) {\n"
                          "    gl_Position  = u_mvp_matrix * vPosition;\n"
                          "    out_texcoord = vTexCoord;\n"
                          "}\n";

  gVertexShaderObject = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(gVertexShaderObject, 1, &vertSrc, NULL);
  glCompileShader(gVertexShaderObject);
  if (![self checkShader:gVertexShaderObject name:"Vertex"])
    return;

  // ── Fragment Shader ────────────────────────
  const GLchar *fragSrc = "#version 410 core\n"
                          "in vec2 out_texcoord;\n"
                          "out vec4 fragColor;\n"
                          "uniform sampler2D u_texture0;\n"
                          "void main(void) {\n"
                          "    fragColor = texture(u_texture0, out_texcoord);\n"
                          "}\n";

  gFragmentShaderObject = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(gFragmentShaderObject, 1, &fragSrc, NULL);
  glCompileShader(gFragmentShaderObject);
  if (![self checkShader:gFragmentShaderObject name:"Fragment"])
    return;

  // ── Shader Program ─────────────────────────
  gShaderProgramObject = glCreateProgram();
  glAttachShader(gShaderProgramObject, gVertexShaderObject);
  glAttachShader(gShaderProgramObject, gFragmentShaderObject);
  glBindAttribLocation(gShaderProgramObject, AMC_ATTRIBUTE_POSITION,
                       "vPosition");
  glBindAttribLocation(gShaderProgramObject, AMC_ATTRIBUTE_TEXCOORD,
                       "vTexCoord");
  glLinkProgram(gShaderProgramObject);
  if (![self checkProgram:gShaderProgramObject])
    return;

  // ── Uniform locations ──────────────────────
  gMvpUniform = glGetUniformLocation(gShaderProgramObject, "u_mvp_matrix");
  textureSamplerUniform =
      glGetUniformLocation(gShaderProgramObject, "u_texture0");

  // ── Geometry (CCW TRIANGLE_FAN rectangle) ──
  const GLfloat vertices[] = {
      -1.0f, 1.0f,  0.0f, // top-left
      -1.0f, -1.0f, 0.0f, // bottom-left
      1.0f,  -1.0f, 0.0f, // bottom-right
      1.0f,  1.0f,  0.0f  // top-right
  };
  const GLfloat texcoords[] = {
      0.0f, 0.0f, // top-left vertex -> top-left of image (uv 0,0)
      0.0f, 1.0f, // bottom-left vertex -> bottom-left of image (uv 0,1)
      1.0f, 1.0f, // bottom-right vertex -> bottom-right of image (uv 1,1)
      1.0f, 0.0f  // top-right vertex -> top-right of image (uv 1,0)
  };

  glGenVertexArrays(1, &gVao);
  glBindVertexArray(gVao);

  glGenBuffers(1, &gVbo_position);
  glBindBuffer(GL_ARRAY_BUFFER, gVbo_position);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glGenBuffers(1, &gVbo_texcoord);
  glBindBuffer(GL_ARRAY_BUFFER, gVbo_texcoord);
  glBufferData(GL_ARRAY_BUFFER, sizeof(texcoords), texcoords, GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD);
  glBindBuffer(GL_ARRAY_BUFFER, 0);

  glBindVertexArray(0);

  // ── Texture ────────────────────────────────
  texture_smiley = [self loadGLTexture:"Smiley.bmp"];

  // ── GL state ───────────────────────────────
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  glEnable(GL_DEPTH_TEST);

  // ── Projection ────────────────────────────
  mat4_perspective(gPerspectiveProjectionMatrix, 45.0f, 800.0f / 600.0f, 0.1f,
                   100.0f);
}

// ── Shader / program compile-check helpers ───
- (BOOL)checkShader:(GLuint)shader name:(const char *)name {
  GLint status = GL_FALSE;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
  if (status == GL_FALSE) {
    GLint len = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &len);
    if (len > 0) {
      char *log = (char *)malloc(len);
      glGetShaderInfoLog(shader, len, NULL, log);
      fprintf(gpFile, "%s Shader compile error: %s\n", name, log);
      free(log);
    }
    return NO;
  }
  return YES;
}

- (BOOL)checkProgram:(GLuint)program {
  GLint status = GL_FALSE;
  glGetProgramiv(program, GL_LINK_STATUS, &status);
  if (status == GL_FALSE) {
    GLint len = 0;
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &len);
    if (len > 0) {
      char *log = (char *)malloc(len);
      glGetProgramInfoLog(program, len, NULL, log);
      fprintf(gpFile, "Program link error: %s\n", log);
      free(log);
    }
    return NO;
  }
  return YES;
}

// ── Texture loader ───────────────────────────
- (GLuint)loadGLTexture:(const char *)fileName {
  NSString *appDir = [[NSBundle mainBundle] bundlePath];
  NSString *parentDir = [appDir stringByDeletingLastPathComponent];
  NSString *fullPath =
      [NSString stringWithFormat:@"%@/%s", parentDir, fileName];

  NSImage *nsImage = [[NSImage alloc] initWithContentsOfFile:fullPath];
  if (nsImage == nil) {
    fprintf(gpFile, "ERROR: Cannot load texture: %s\n", fileName);
    return 0;
  }

  CGImageRef cgImage = [nsImage CGImageForProposedRect:nil
                                               context:nil
                                                 hints:nil];
  if (cgImage == NULL) {
    fprintf(gpFile, "ERROR: Cannot convert to CGImage: %s\n", fileName);
    [nsImage release];
    return 0;
  }

  GLsizei width = (GLsizei)CGImageGetWidth(cgImage);
  GLsizei height = (GLsizei)CGImageGetHeight(cgImage);

  CFDataRef cfData = CGDataProviderCopyData(CGImageGetDataProvider(cgImage));

  GLuint tex;
  glGenTextures(1, &tex);
  glBindTexture(GL_TEXTURE_2D, tex);
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  // BMP data from CoreGraphics comes out as BGRA
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, CFDataGetBytePtr(cfData));
  glGenerateMipmap(GL_TEXTURE_2D);
  glBindTexture(GL_TEXTURE_2D, 0);

  CFRelease(cfData);
  [nsImage release];

  fprintf(gpFile, "Texture loaded: %s (%dx%d)\n", fileName, width, height);
  return tex;
}

// ── Resize ───────────────────────────────────
- (void)resize:(int)width:(int)height {
  if (height <= 0)
    height = 1;
  glViewport(0, 0, (GLsizei)width, (GLsizei)height);
  mat4_perspective(gPerspectiveProjectionMatrix, 45.0f,
                   (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

// ── Render ───────────────────────────────────
- (void)myDisplay {
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
  glUseProgram(gShaderProgramObject);

  mat4 modelView, mvp;
  mat4_identity(modelView);
  mat4_identity(mvp);
  mat4_translate(modelView, 0.0f, 0.0f, -6.0f);
  mat4_multiply(mvp, gPerspectiveProjectionMatrix, modelView);

  glUniformMatrix4fv(gMvpUniform, 1, GL_FALSE, mvp);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, texture_smiley);
  glUniform1i(textureSamplerUniform, 0);

  glBindVertexArray(gVao);
  glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
  glBindVertexArray(0);

  glUseProgram(0);
}

// ── Update (animation goes here) ─────────────
- (void)myUpdate { /* nothing yet */
}

// ── GL info ──────────────────────────────────
- (void)printGLInfo {
  fprintf(gpFile, "OpenGL Vendor   : %s\n", glGetString(GL_VENDOR));
  fprintf(gpFile, "OpenGL Renderer : %s\n", glGetString(GL_RENDERER));
  fprintf(gpFile, "OpenGL Version  : %s\n", glGetString(GL_VERSION));
  fprintf(gpFile, "GLSL Version    : %s\n",
          glGetString(GL_SHADING_LANGUAGE_VERSION));
}

// ── Cleanup ───────────────────────────────────
- (void)uninitialize {
  if (displayLink) {
    CVDisplayLinkStop(displayLink);
    CVDisplayLinkRelease(displayLink);
    displayLink = NULL;
  }

  if (texture_smiley) {
    glDeleteTextures(1, &texture_smiley);
    texture_smiley = 0;
  }

  if (gVbo_texcoord) {
    glDeleteBuffers(1, &gVbo_texcoord);
    gVbo_texcoord = 0;
  }
  if (gVbo_position) {
    glDeleteBuffers(1, &gVbo_position);
    gVbo_position = 0;
  }
  if (gVao) {
    glDeleteVertexArrays(1, &gVao);
    gVao = 0;
  }

  if (gShaderProgramObject) {
    GLsizei count = 0;
    glGetProgramiv(gShaderProgramObject, GL_ATTACHED_SHADERS, &count);
    if (count > 0) {
      GLuint *shaders = (GLuint *)malloc(sizeof(GLuint) * count);
      if (shaders) {
        glGetAttachedShaders(gShaderProgramObject, count, &count, shaders);
        for (GLsizei i = 0; i < count; i++) {
          glDetachShader(gShaderProgramObject, shaders[i]);
          glDeleteShader(shaders[i]);
        }
        free(shaders);
      }
    }
    glDeleteProgram(gShaderProgramObject);
    gShaderProgramObject = 0;
  }

  fprintf(gpFile, "OpenGL uninitialized successfully.\n");
}

- (void)dealloc {
  [super dealloc];
}

@end