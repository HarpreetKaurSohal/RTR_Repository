#import <Cocoa/Cocoa.h>           //like Windows.h
#import <Foundation/Foundation.h> //like stdio.h

// for graphics
#import "vmath.h"
#import <OpenGL/gl3.h> //in mac PP started when they had MacOS 3.x therefore 3
#import <OpenGL/gl3ext.h>
#import <QuartzCore/CVDisplayLink.h>

enum {
  AMC_ATTRIBUTE_POSITION = 0,
  AMC_ATTRIBUTE_TEXCOORD,
  AMC_ATTRIBUTE_NORMAL
};

// global function declaration
#ifdef __cplusplus
extern "C" {
#endif
CVReturn myDisplayLinkCallback(CVDisplayLinkRef, const CVTimeStamp *,
                               const CVTimeStamp *, CVOptionFlags,
                               CVOptionFlags *, void *);
#ifdef __cplusplus
}
#endif

// Global variable
FILE *gpFile = nil;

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

@implementation GLView
// global variables
{
@private
  CVDisplayLinkRef displayLink;

  GLuint shaderProgramObject;

  GLuint vao;
  GLuint vbo_position;
  GLuint vbo_texcoord;
  GLuint mvpMatrixUniform;

  mat4 perspectiveProjectionMatrix;

  // Rotation angles
  GLfloat angleCube;

  // Texture variable
  GLuint textureKundali;
  GLuint textureSamplerUniform;

  // FBO related variables
  GLuint fbo;
  GLuint rbo;
  GLuint fbo_texture;
  int fbo_width, fbo_height;
  int fboResult;

  // Sphere related variables
  GLuint shaderProgramObject_sphere;
  GLuint vao_sphere;
  GLuint vbo_position_sphere;
  GLuint vbo_normal_sphere;
  GLuint vbo_element_sphere;

  GLuint modelMatrixUniform_sphere;
  GLuint viewMatrixUniform_sphere;
  GLuint projectionMatrixUniform_sphere;

  GLuint laUniform_sphere;
  GLuint ldUniform_sphere;
  GLuint lsUniform_sphere;
  GLuint kaUniform_sphere;
  GLuint kdUniform_sphere;
  GLuint ksUniform_sphere;
  GLuint materialShininessUniform_sphere;
  GLuint lightPositionUniform_sphere;
  GLuint LKeyPressedUniform_sphere;
  BOOL bLight;

  GLfloat lightAmbient[4];
  GLfloat lightDiffused[4];
  GLfloat lightSpecular[4];
  GLfloat lightPosition[4];
  GLfloat materialAmbient[4];
  GLfloat materialDiffused[4];
  GLfloat materialSpecular[4];
  GLfloat materialShininess;

  int numVertices_sphere;
  int numElements_sphere;

  mat4 perspectiveProjectionMatrix_sphere;
}

- (id)initWithFrame:(NSRect)frame {
  // code
  self = [super initWithFrame:frame];

  if (self) {
    [[self window] setContentView:self];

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
    [[self layer] setBackgroundColor:[[NSColor blackColor] CGColor]];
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
  CVDisplayLinkSetOutputCallback(displayLink, &myDisplayLinkCallback,
                                 (__bridge void *)self);
  // convert NS pixel format to CGl pixel format
  CGLPixelFormatObj cglPixelFormat = [[self pixelFormat] CGLPixelFormatObj];
  // convert NS opengl format to CGl opengl format
  CGLContextObj cglContext = [[self openGLContext] CGLContextObj];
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
  CGLLockContext([[self openGLContext] CGLContextObj]);

  NSRect viewRect = [self convertRectToBacking:[self bounds]];
  int width = (int)viewRect.size.width;
  int height = (int)viewRect.size.height;
  [self resize:width:height];
  CGLUnlockContext([[self openGLContext] CGLContextObj]);
}

- (void)drawView {
  // code
  [[self openGLContext] makeCurrentContext];
  CGLLockContext([[self openGLContext] CGLContextObj]);
  [self display];
  [self myUpdate];
  // double buffer = swapBuffers
  CGLFlushDrawable([[self openGLContext] CGLContextObj]);

  CGLUnlockContext([[self openGLContext] CGLContextObj]);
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
    if (bLight == YES)
      bLight = NO;
    else
      bLight = YES;
    break;
  default:
    break;
  }
}

- (void)mouseDown:(NSEvent *)event {
  // code
}

- (void)dealloc {
  // code
  [super dealloc];
}

- (GLuint)loadGLTexture:(const char *)textureFileName {
  // code
  NSBundle *appBundle = [NSBundle mainBundle];
  NSString *appDirPath = [appBundle bundlePath];
  NSString *parentDirPath = [appDirPath stringByDeletingLastPathComponent];
  // get full texture file path as NSString
  NSString *textureFileNameWithPath =
      [NSString stringWithFormat:@"%@/%s", parentDirPath, textureFileName];
  // get NS image of our texture file
  NSImage *nsImage =
      [[NSImage alloc] initWithContentsOfFile:textureFileNameWithPath];
  if (!nsImage)
    return 0;

  // convert NSImage to CGImage
  CGImageRef cgImage = [nsImage CGImageForProposedRect:nil
                                               context:nil
                                                 hints:nil];
  // get width and height of image
  int imageWidth = (int)CGImageGetWidth(cgImage);
  int imageHeight = (int)CGImageGetHeight(cgImage);

  // Allocate memory for image data (RGBA = 4 bytes per pixel)
  void *imageData = malloc(imageWidth * imageHeight * 4);
  if (!imageData) {
    [nsImage release];
    return 0;
  }

  // Create a new bitmap context to draw the flipped image
  CGColorSpaceRef colorSpace = CGColorSpaceCreateDeviceRGB();
  CGContextRef context = CGBitmapContextCreate(
      imageData, imageWidth, imageHeight, 8, imageWidth * 4, colorSpace,
      kCGImageAlphaPremultipliedLast | kCGBitmapByteOrder32Big);

  // FLIP IMAGE VERTICALLY
  // OpenGL origin is bottom-left, CGImage origin is top-left
  CGContextTranslateCTM(context, 0, imageHeight);
  CGContextScaleCTM(context, 1.0, -1.0);

  // Draw the image into the context (this will flip it)
  CGContextDrawImage(context, CGRectMake(0, 0, imageWidth, imageHeight),
                     cgImage);

  // Clean up context resources
  CGContextRelease(context);
  CGColorSpaceRelease(colorSpace);

  // Generate OpenGL texture object
  GLuint texture;
  glGenTextures(1, &texture);

  // Bind to the newly created texture object
  glBindTexture(GL_TEXTURE_2D, texture);

  // Unpack the image in memory for faster loading
  glPixelStorei(GL_UNPACK_ALIGNMENT, 4);

  // Mipmapping and filtering
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);

  // Upload texture data to GPU
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, imageWidth, imageHeight, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, imageData);
  glGenerateMipmap(GL_TEXTURE_2D);

  // Final cleanup
  glBindTexture(GL_TEXTURE_2D, 0);
  free(imageData);
  [nsImage release];

  return texture;
}

- (void)getSphereVertexData:(float *)
                        pos:(float *)norm
                           :(float *)tex
                           :(unsigned short *)el {
  int i, j;
  int slices = 30;
  int stacks = 30;
  float radius = 1.0f;

  int count = 0;
  int texCount = 0;
  for (i = 0; i <= stacks; i++) {
    float lat0 = M_PI * (-0.5 + (float)(i) / stacks);
    float z0 = radius * sin(lat0);
    float r0 = radius * cos(lat0);

    for (j = 0; j <= slices; j++) {
      float lng = 2 * M_PI * (float)(j) / slices;
      float x = r0 * cos(lng);
      float y = r0 * sin(lng);

      pos[count] = x;
      norm[count] = x / radius;
      count++;
      pos[count] = y;
      norm[count] = y / radius;
      count++;
      pos[count] = z0;
      norm[count] = z0 / radius;
      count++;

      tex[texCount++] = (float)j / slices;
      tex[texCount++] = (float)i / stacks;
    }
  }

  int elCount = 0;
  for (i = 0; i < stacks; i++) {
    for (j = 0; j < slices; j++) {
      int first = (i * (slices + 1)) + j;
      int second = first + slices + 1;

      el[elCount++] = first;
      el[elCount++] = second;
      el[elCount++] = first + 1;

      el[elCount++] = second;
      el[elCount++] = second + 1;
      el[elCount++] = first + 1;
    }
  }
  numVertices_sphere = (stacks + 1) * (slices + 1);
  numElements_sphere = stacks * slices * 6;
}

- (BOOL)createAndPrepareFboForDrawing:(int)width:(int)height {
  GLint maxRenderBufferSize;
  glGetIntegerv(GL_MAX_RENDERBUFFER_SIZE, &maxRenderBufferSize);
  if (maxRenderBufferSize <= width || maxRenderBufferSize <= height) {
    fprintf(gpFile, "FBO width/height exceeds max render buffer size\n");
    return NO;
  }

  glGenFramebuffers(1, &fbo);
  glBindFramebuffer(GL_FRAMEBUFFER, fbo);

  glGenRenderbuffers(1, &rbo);
  glBindRenderbuffer(GL_RENDERBUFFER, rbo);
  glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width, height);

  glGenTextures(1, &fbo_texture);
  glBindTexture(GL_TEXTURE_2D, fbo_texture);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB,
               GL_UNSIGNED_SHORT_5_6_5, NULL);

  glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                         fbo_texture, 0);
  glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                            GL_RENDERBUFFER, rbo);

  if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
    fprintf(gpFile, "FBO is not complete\n");
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    return NO;
  }

  glBindFramebuffer(GL_FRAMEBUFFER, 0);
  return YES;
}

- (int)initialize_sphere {
  // Shaders
  GLuint vertexShaderObject_sphere = glCreateShader(GL_VERTEX_SHADER);
  const GLchar *vertexShaderSourceCode_sphere =
      "#version 410 core\n"
      "in vec4 aPosition;\n"
      "in vec3 aNormal;\n"
      "out vec3 out_transformedNormals;\n"
      "out vec3 out_lightDirection;\n"
      "out vec3 out_viewerVector;\n"
      "uniform mat4 uModelMatrix;\n"
      "uniform mat4 uViewMatrix;\n"
      "uniform mat4 uProjectionMatrix;\n"
      "uniform vec4 uLightPosition;\n"
      "uniform int uLKeyPress;\n"
      "void main(void) {\n"
      "if(uLKeyPress == 1) {\n"
      "vec4 eyeCoordinates = uViewMatrix * uModelMatrix * aPosition;\n"
      "mat3 normalMatrix = mat3(uViewMatrix * uModelMatrix);\n"
      "out_transformedNormals = normalMatrix * aNormal;\n"
      "out_lightDirection = vec3(uLightPosition - eyeCoordinates);\n"
      "out_viewerVector = -eyeCoordinates.xyz;\n"
      "}\n"
      "gl_Position = uProjectionMatrix * uViewMatrix * uModelMatrix * "
      "aPosition;\n"
      "}\n";

  glShaderSource(vertexShaderObject_sphere, 1,
                 (const GLchar **)&vertexShaderSourceCode_sphere, NULL);
  glCompileShader(vertexShaderObject_sphere);
  // Error checking (omitted for brevity)

  GLuint fragmentShaderObject_sphere = glCreateShader(GL_FRAGMENT_SHADER);
  const GLchar *fragmentShaderSourceCode_sphere =
      "#version 410 core\n"
      "in vec3 out_transformedNormals;\n"
      "in vec3 out_lightDirection;\n"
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
      "if(uLKeyPress == 1) {\n"
      "vec3 normalisedTransformedNormals = normalize(out_transformedNormals);\n"
      "vec3 normalisedLightDirection = normalize(out_lightDirection);\n"
      "vec3 normalisedViewerVector = normalize(out_viewerVector);\n"
      "vec3 ambientLight = uLa * uKa;\n"
      "vec3 diffusedLight = uLd * uKd * max(dot(normalisedLightDirection, "
      "normalisedTransformedNormals), 0.0);\n"
      "vec3 reflectionVector = reflect(-normalisedLightDirection, "
      "normalisedTransformedNormals);\n"
      "vec3 specularLight = uLs * uKs * pow(max(dot(reflectionVector, "
      "normalisedViewerVector), 0.0), uMaterialShininess);\n"
      "FragColor = vec4(ambientLight + diffusedLight + specularLight, 1.0);\n"
      "} else {\n"
      "FragColor = vec4(1.0, 1.0, 1.0, 1.0);\n"
      "}\n"
      "}\n";

  glShaderSource(fragmentShaderObject_sphere, 1,
                 (const GLchar **)&fragmentShaderSourceCode_sphere, NULL);
  glCompileShader(fragmentShaderObject_sphere);
  // Error checking (omitted for brevity)

  shaderProgramObject_sphere = glCreateProgram();
  glAttachShader(shaderProgramObject_sphere, vertexShaderObject_sphere);
  glAttachShader(shaderProgramObject_sphere, fragmentShaderObject_sphere);
  glBindAttribLocation(shaderProgramObject_sphere, AMC_ATTRIBUTE_POSITION,
                       "aPosition");
  glBindAttribLocation(shaderProgramObject_sphere, AMC_ATTRIBUTE_NORMAL,
                       "aNormal");
  glLinkProgram(shaderProgramObject_sphere);
  // Error checking (omitted for brevity)

  modelMatrixUniform_sphere =
      glGetUniformLocation(shaderProgramObject_sphere, "uModelMatrix");
  viewMatrixUniform_sphere =
      glGetUniformLocation(shaderProgramObject_sphere, "uViewMatrix");
  projectionMatrixUniform_sphere =
      glGetUniformLocation(shaderProgramObject_sphere, "uProjectionMatrix");
  laUniform_sphere = glGetUniformLocation(shaderProgramObject_sphere, "uLa");
  ldUniform_sphere = glGetUniformLocation(shaderProgramObject_sphere, "uLd");
  lsUniform_sphere = glGetUniformLocation(shaderProgramObject_sphere, "uLs");
  kaUniform_sphere = glGetUniformLocation(shaderProgramObject_sphere, "uKa");
  kdUniform_sphere = glGetUniformLocation(shaderProgramObject_sphere, "uKd");
  ksUniform_sphere = glGetUniformLocation(shaderProgramObject_sphere, "uKs");
  lightPositionUniform_sphere =
      glGetUniformLocation(shaderProgramObject_sphere, "uLightPosition");
  materialShininessUniform_sphere =
      glGetUniformLocation(shaderProgramObject_sphere, "uMaterialShininess");
  LKeyPressedUniform_sphere =
      glGetUniformLocation(shaderProgramObject_sphere, "uLKeyPress");

  float vertices[1000 * 3], normals[1000 * 3], textures[1000 * 2];
  unsigned short elements[3000 * 3];
  [self getSphereVertexData:vertices:normals:textures:elements];

  glGenVertexArrays(1, &vao_sphere);
  glBindVertexArray(vao_sphere);
  glGenBuffers(1, &vbo_position_sphere);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_position_sphere);
  glBufferData(GL_ARRAY_BUFFER, numVertices_sphere * 3 * sizeof(float),
               vertices, GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

  glGenBuffers(1, &vbo_normal_sphere);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_normal_sphere);
  glBufferData(GL_ARRAY_BUFFER, numVertices_sphere * 3 * sizeof(float), normals,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_NORMAL);

  glGenBuffers(1, &vbo_element_sphere);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element_sphere);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER,
               numElements_sphere * sizeof(unsigned short), elements,
               GL_STATIC_DRAW);

  glBindVertexArray(0);

  return 0;
}

- (void)display_sphere {
  if (fbo)
    glBindFramebuffer(GL_FRAMEBUFFER, fbo);
  glViewport(0, 0, fbo_width, fbo_height);
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glUseProgram(shaderProgramObject_sphere);

  mat4 modelMatrix, viewMatrix;
  mat4_identity(modelMatrix);
  mat4_identity(viewMatrix);
  mat4_translate(modelMatrix, 0.0f, 0.0f, -3.0f);

  glUniformMatrix4fv(modelMatrixUniform_sphere, 1, GL_FALSE, modelMatrix);
  glUniformMatrix4fv(viewMatrixUniform_sphere, 1, GL_FALSE, viewMatrix);
  glUniformMatrix4fv(projectionMatrixUniform_sphere, 1, GL_FALSE,
                     perspectiveProjectionMatrix_sphere);

  if (bLight) {
    glUniform3fv(laUniform_sphere, 1, lightAmbient);
    glUniform3fv(ldUniform_sphere, 1, lightDiffused);
    glUniform3fv(lsUniform_sphere, 1, lightSpecular);
    glUniform3fv(kaUniform_sphere, 1, materialAmbient);
    glUniform3fv(kdUniform_sphere, 1, materialDiffused);
    glUniform3fv(ksUniform_sphere, 1, materialSpecular);
    glUniform1f(materialShininessUniform_sphere, materialShininess);
    glUniform4fv(lightPositionUniform_sphere, 1, lightPosition);
    glUniform1i(LKeyPressedUniform_sphere, 1);
  } else {
    glUniform1i(LKeyPressedUniform_sphere, 0);
  }

  glBindVertexArray(vao_sphere);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, vbo_element_sphere);
  glDrawElements(GL_TRIANGLES, numElements_sphere, GL_UNSIGNED_SHORT, 0);
  glBindVertexArray(0);

  glUseProgram(0);
  glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

- (int)initialize {
  // code
  [self printGLInfo];

  // Vertex Shader
  GLuint vertexShaderObject = glCreateShader(GL_VERTEX_SHADER);

  const GLchar *vertexShaderSourceCode =
      "#version 410 core"
      "\n"
      "in vec4 vPosition;\n"
      "in vec2 vTexCoord;\n"
      "out vec2 out_texcoord;\n"
      "uniform mat4 u_mvp_matrix;\n"
      "void main(void) {\n"
      "gl_Position = u_mvp_matrix * vPosition;\n"
      "out_texcoord = vTexCoord;\n"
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
      "#version 410 core"
      "\n"
      "in vec2 out_texcoord;\n"
      "uniform sampler2D u_texture0;\n"
      "out vec4 fragColor;\n"
      "void main(void) \n"
      "{\n"
      "fragColor = texture(u_texture0, out_texcoord);\n"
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
                       "vPosition");
  glBindAttribLocation(shaderProgramObject, AMC_ATTRIBUTE_TEXCOORD,
                       "vTexCoord");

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

  mvpMatrixUniform = glGetUniformLocation(shaderProgramObject, "u_mvp_matrix");
  textureSamplerUniform =
      glGetUniformLocation(shaderProgramObject, "u_texture0");

  const GLfloat cube_position[] = {
      // front
      1.0f, 1.0f, 1.0f,   // top-right of front
      -1.0f, 1.0f, 1.0f,  // top-left of front
      -1.0f, -1.0f, 1.0f, // bottom-left of front
      1.0f, 1.0f, 1.0f,   // top-right of front
      -1.0f, -1.0f, 1.0f, // bottom-left of front
      1.0f, -1.0f, 1.0f,  // bottom-right of front

      // right
      1.0f, 1.0f, -1.0f,  // top-right of right
      1.0f, 1.0f, 1.0f,   // top-left of right
      1.0f, -1.0f, 1.0f,  // bottom-left of right
      1.0f, 1.0f, -1.0f,  // top-right of right
      1.0f, -1.0f, 1.0f,  // bottom-left of right
      1.0f, -1.0f, -1.0f, // bottom-right of right

      // back
      -1.0f, 1.0f, -1.0f,  // top-right of back
      1.0f, 1.0f, -1.0f,   // top-left of back
      1.0f, -1.0f, -1.0f,  // bottom-left of back
      -1.0f, 1.0f, -1.0f,  // top-right of back
      1.0f, -1.0f, -1.0f,  // bottom-left of back
      -1.0f, -1.0f, -1.0f, // bottom-right of back

      // left
      -1.0f, 1.0f, 1.0f,   // top-right of left
      -1.0f, 1.0f, -1.0f,  // top-left of left
      -1.0f, -1.0f, -1.0f, // bottom-left of left
      -1.0f, 1.0f, 1.0f,   // top-right of left
      -1.0f, -1.0f, -1.0f, // bottom-left of left
      -1.0f, -1.0f, 1.0f,  // bottom-right of left

      // top
      1.0f, 1.0f, -1.0f,  // top-right of top
      -1.0f, 1.0f, -1.0f, // top-left of top
      -1.0f, 1.0f, 1.0f,  // bottom-left of top
      1.0f, 1.0f, -1.0f,  // top-right of top
      -1.0f, 1.0f, 1.0f,  // bottom-left of top
      1.0f, 1.0f, 1.0f,   // bottom-right of top

      // bottom
      1.0f, -1.0f, 1.0f,   // top-right of bottom
      -1.0f, -1.0f, 1.0f,  // top-left of bottom
      -1.0f, -1.0f, -1.0f, // bottom-left of bottom
      1.0f, -1.0f, 1.0f,   // top-right of bottom
      -1.0f, -1.0f, -1.0f, // bottom-left of bottom
      1.0f, -1.0f, -1.0f,  // bottom-right of bottom
  };

  const GLfloat cube_texcoord[] = {
      // front
      1.0f,
      1.0f, // top-right
      0.0f,
      1.0f, // top-left
      0.0f,
      0.0f, // bottom-left
      1.0f,
      1.0f, // top-right
      0.0f,
      0.0f, // bottom-left
      1.0f,
      0.0f, // bottom-right

      // right
      1.0f,
      1.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,

      // back
      1.0f,
      1.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,

      // left
      1.0f,
      1.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,

      // top
      1.0f,
      1.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,

      // bottom
      1.0f,
      1.0f,
      0.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      1.0f,
      0.0f,
      0.0f,
      1.0f,
      0.0f,
  };

  // CUBE
  glGenVertexArrays(1, &vao);
  glBindVertexArray(vao);

  // position
  glGenBuffers(1, &vbo_position);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_position);
  glBufferData(GL_ARRAY_BUFFER, sizeof(cube_position), cube_position,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_POSITION);

  glBindBuffer(GL_ARRAY_BUFFER, 0);

  // texcoord
  glGenBuffers(1, &vbo_texcoord);
  glBindBuffer(GL_ARRAY_BUFFER, vbo_texcoord);
  glBufferData(GL_ARRAY_BUFFER, sizeof(cube_texcoord), cube_texcoord,
               GL_STATIC_DRAW);
  glVertexAttribPointer(AMC_ATTRIBUTE_TEXCOORD, 2, GL_FLOAT, GL_FALSE, 0, NULL);
  glEnableVertexAttribArray(AMC_ATTRIBUTE_TEXCOORD);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);

  // depth related function calls
  glClearDepth(1.0f);
  glEnable(GL_DEPTH_TEST);
  glDepthFunc(GL_LEQUAL);

  textureKundali = [self loadGLTexture:"Kundali.bmp"];

  // Light and Material init
  bLight = NO;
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

  fbo_width = 512;
  fbo_height = 512;
  if ([self createAndPrepareFboForDrawing:fbo_width:fbo_height]) {
    fboResult = [self initialize_sphere];
  }

  mat4_perspective(perspectiveProjectionMatrix_sphere, 45.0f,
                   (float)fbo_width / (float)fbo_height, 0.1f, 100.0f);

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

  // perspective projection
  mat4_perspective(perspectiveProjectionMatrix, 45.0f,
                   (GLfloat)width / (GLfloat)height, 0.1f, 100.0f);
}

- (void)display {
  // code
  if (fboResult == 0)
    [self display_sphere];

  NSRect viewRect = [self convertRectToBacking:[self bounds]];
  glViewport(0, 0, (GLsizei)viewRect.size.width, (GLsizei)viewRect.size.height);
  glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  glUseProgram(shaderProgramObject);

  mat4 modelViewMatrix;
  mat4 rotationMatrix;
  mat4 modelViewProjectionMatrix;

  mat4_identity(modelViewMatrix);
  mat4_identity(rotationMatrix);
  mat4_identity(modelViewProjectionMatrix);

  mat4_translate(modelViewMatrix, 0.0f, 0.0f, -6.0f);

  mat4 rotationMatrixX, rotationMatrixY, rotationMatrixZ;
  mat4_rotateX(rotationMatrixX, angleCube);
  mat4_rotateY(rotationMatrixY, angleCube);
  mat4_rotateZ(rotationMatrixZ, angleCube);

  mat4_multiply(rotationMatrix, rotationMatrixX, rotationMatrixY);
  mat4_multiply(rotationMatrix, rotationMatrix, rotationMatrixZ);

  mat4_multiply(modelViewMatrix, modelViewMatrix, rotationMatrix);

  // order of multiplication is important
  mat4_multiply(modelViewProjectionMatrix, perspectiveProjectionMatrix,
                modelViewMatrix);

  glUniformMatrix4fv(mvpMatrixUniform, 1, GL_FALSE, modelViewProjectionMatrix);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, fbo_texture);
  glUniform1i(textureSamplerUniform, 0);

  glBindVertexArray(vao);
  glDrawArrays(GL_TRIANGLES, 0, 36);
  glBindTexture(GL_TEXTURE_2D, 0);
  glBindVertexArray(0);

  glUseProgram(0);
}

- (void)myUpdate {
  // code
  angleCube += 1.0f;
  if (angleCube >= 360.0f) {
    angleCube -= 360.0f;
  }
}

- (void)uninitialize {
  // code
  if (vao) {
    glDeleteVertexArrays(1, &vao);
    vao = 0;
  }
  if (vao_sphere) {
    glDeleteVertexArrays(1, &vao_sphere);
    vao_sphere = 0;
  }

  // clear textures
  if (textureKundali) {
    glDeleteTextures(1, &textureKundali);
    textureKundali = 0;
  }
  if (fbo_texture) {
    glDeleteTextures(1, &fbo_texture);
    fbo_texture = 0;
  }
  if (fbo) {
    glDeleteFramebuffers(1, &fbo);
    fbo = 0;
  }
  if (rbo) {
    glDeleteRenderbuffers(1, &rbo);
    rbo = 0;
  }

  if (vbo_texcoord) {
    glDeleteBuffers(1, &vbo_texcoord);
    vbo_texcoord = 0;
  }
  if (vbo_position) {
    glDeleteBuffers(1, &vbo_position);
    vbo_position = 0;
  }
  if (vbo_position_sphere)
    glDeleteBuffers(1, &vbo_position_sphere);
  if (vbo_normal_sphere)
    glDeleteBuffers(1, &vbo_normal_sphere);
  if (vbo_element_sphere)
    glDeleteBuffers(1, &vbo_element_sphere);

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
  if (shaderProgramObject_sphere) {
    glUseProgram(shaderProgramObject_sphere);
    GLsizei shaderCount;
    GLuint *pShaders = NULL;
    glGetAttachedShaders(shaderProgramObject_sphere, 0, &shaderCount, NULL);
    if (shaderCount > 0) {
      pShaders = (GLuint *)malloc(sizeof(GLuint) * shaderCount);
      if (pShaders) {
        glGetAttachedShaders(shaderProgramObject_sphere, shaderCount,
                             &shaderCount, pShaders);
        for (GLsizei i = 0; i < shaderCount; i++) {
          glDetachShader(shaderProgramObject_sphere, pShaders[i]);
          glDeleteShader(pShaders[i]);
        }
        free(pShaders);
      }
    }
    glDeleteProgram(shaderProgramObject_sphere);
    shaderProgramObject_sphere = 0;
    glUseProgram(0);
  }
}

@end
