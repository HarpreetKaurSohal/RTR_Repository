#define GL_SILENCE_DEPRECATION

#import <Cocoa/Cocoa.h>           //like Windows.h
#import <Foundation/Foundation.h> //like stdio.h

// for graphics
#import <OpenGL/gl3.h> //in mac PP started when they had MacOS 3.x therefore 3
#import <OpenGL/gl3ext.h>
#import <QuartzCore/CVDisplayLink.h>

@class GLView; // forward declaration needed by the callback below

// global function declaration
CVReturn myDisplayLinkCallback(CVDisplayLinkRef displayLink,
                               const CVTimeStamp *now,
                               const CVTimeStamp *outputTime,
                               CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
                               void *displayLinkContext);

// Global variable
FILE *gpFile = nil;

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

@implementation GLView
// global variables
{
@private
  CVDisplayLinkRef displayLink;
}

// returns object's identity
- (id)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame]; // revise: eventBubbling
  if (self) {
    // code
    [[self window] setContentView:self]; // set view as content view of the
                                         // window. //similar to line 51
    // insted of using basic drawRect() to pain the background of the view we
    // will use a openGL complient way. because basic drawRect() is same a
    // WM_PAINT message in windowsOS. which we had to replace latern on with
    // openGL. glClearColor(); lets implement the openGL complient way of
    // drawRect().

    // NSOpenGL pixel format attributes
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
    // CG = core graphics

    // Create NSOpenGL pixel format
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

    // set view's pixel format with our created pixel format
    [self setPixelFormat:pixelFormat];
    // set view's openGL context with our created openGL context
    [self setOpenGLContext:glContext];

    [self setWantsLayer:YES]; // set wantsLayer to YES to enable openGL because
                              // my os is above mavrick.
    NSColor *backgroundColor =
        [NSColor blackColor]; // blackColor is a special method which internally
                              // handles alloc and init.
    struct CGColor *bgColor =
        [backgroundColor CGColor]; // CGColor is a special method which
                                   // internally handles alloc and init.
    [[self layer] setBackgroundColor:bgColor];
  }
  return self;
}

- (CVReturn)getFrameForTime:(CVTimeStamp)time {
  // code
  NSAutoreleasePool *pool = [[NSAutoreleasePool alloc] init];
  [self drawView];
  [pool release];
  return kCVReturnSuccess;
}

- (void)prepareOpenGL {
  // code
  [super prepareOpenGL];
  // make the openGL context the current context
  [[self openGLContext] makeCurrentContext];
  GLint swapInterval = 1;
  [[self openGLContext] setValues:&swapInterval
                     forParameter:NSOpenGLCPSwapInterval];
  [self initialize];

  // Create and start the display link
  CVDisplayLinkCreateWithActiveCGDisplays(&displayLink);
  CVDisplayLinkSetOutputCallback(displayLink, myDisplayLinkCallback,
                                 (__bridge void *)self);
  CGLContextObj cglContext = [[self openGLContext] CGLContextObj];
  CGLPixelFormatObj cglPixelFormat = [[self pixelFormat] CGLPixelFormatObj];
  CVDisplayLinkSetCurrentCGDisplayFromOpenGLContext(displayLink, cglContext,
                                                    cglPixelFormat);
  CVDisplayLinkStart(displayLink);
}

- (void)drawRect:(NSRect)dirtyRect {
  // code
}

// Currently window will take all the users event
// its our jon as developer to make our view respond to the users event.
// This is called as Responder Chain.
// Hey window please drop your respondership and give that to me.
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
    [self release];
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

- (void)mouseDown:(NSEvent *)event {
  // code
}

- (int)initialize {
  // code
  [self printGLInfo];
  // Blue background
  glClearColor(0.0f, 0.0f, 1.0f, 1.0f);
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
}

- (void)drawView {
  [[self openGLContext] makeCurrentContext];
  CGLLockContext([[self openGLContext] CGLContextObj]);

  // Clear to blue
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

  CGLFlushDrawable([[self openGLContext] CGLContextObj]);
  CGLUnlockContext([[self openGLContext] CGLContextObj]);
}

- (void)display {
  // code
}

- (void)myUpdate {
  // code
}

- (void)uninitialize {
  // code
  if (displayLink) {
    CVDisplayLinkStop(displayLink);
    CVDisplayLinkRelease(displayLink);
    displayLink = nil;
  }
}

- (void)dealloc {
  // code
  //  [text release]; //NSString is a special variable, so event if its global
  //  we don't need to release it or alloc it while using it.
  [super dealloc];
}

@end

// CVDisplayLink callback — defined here so GLView's full @interface is visible
CVReturn myDisplayLinkCallback(CVDisplayLinkRef displayLink,
                               const CVTimeStamp *now,
                               const CVTimeStamp *outputTime,
                               CVOptionFlags flagsIn, CVOptionFlags *flagsOut,
                               void *displayLinkContext) {
  return [(__bridge GLView *)displayLinkContext getFrameForTime:*outputTime];
}
