#import <Cocoa/Cocoa.h>           //like Windows.h
#import <Foundation/Foundation.h> //like stdio.h

@interface AppDelegate : NSObject <NSApplicationDelegate, NSWindowDelegate>
@end

@interface MyView : NSView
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
  MyView *view;
}
- (void)applicationDidFinishLaunching:(NSNotification *)notification
// applicationDidFinishLaunching is coming from NSApplicationDelegate protocol
{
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
  view =
      [[MyView alloc] initWithFrame:winRect]; // want to create view as a global
                                              // object, therefore line 28.
  // initWithFrame is constructor
  [window setContentView:view]; // set view as content view of the window.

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
  [view release];
  [window release];
  [super dealloc];
}

@end

@implementation MyView
// global variables
{
@private
  NSString *text;
}

// returns object's identity
- (id)initWithFrame:(NSRect)frame {
  self = [super initWithFrame:frame]; // revise: eventBubbling
  if (self) {
    // code
    [[self window] setContentView:self]; // set view as content view of the
                                         // window. //similar to line 51
    text = @"Hello World";
    // insted of using basic drawRect() to pain the background of the view we
    // will use a openGL complient way. because basic drawRect() is same a
    // WM_PAINT message in windowsOS. which we had to replace latern on with
    // openGL. glClearColor(); lets implement the openGL complient way of
    // drawRect().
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

- (void)drawRect:(NSRect)dirtyRect {
  // code
  NSFont *textFont = [NSFont fontWithName:@"Helvetica" size:32.0];
  NSColor *textColor = [NSColor colorWithDeviceRed:0.0
                                             green:1.0
                                              blue:0.0
                                             alpha:1.0];
  // lets create attributes using NSDictionary (creating something like a
  // object)
  NSDictionary *dictionary = [NSDictionary
      dictionaryWithObjectsAndKeys:textFont, NSFontAttributeName, textColor,
                                   NSForegroundColorAttributeName, nil];
  NSSize textSize = [text sizeWithAttributes:dictionary];

  // now we will calculate the position of the text
  NSPoint point;
  point.x = (dirtyRect.size.width / 2.0) - (textSize.width / 2.0);
  point.y = (dirtyRect.size.height / 2.0) - (textSize.height / 2.0) +
            12;                                       // 12: margin from top
  [text drawAtPoint:point withAttributes:dictionary]; // WindowOS: drawText()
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
    text = @"'F' or 'f' key is pressed";
    [[self window] toggleFullScreen:self];
    break;
  default:
    break;
  }
}

- (void)mouseDown:(NSEvent *)event {
  // code
  text = @"Left mouse button is clicked";
  [self setNeedsDisplay:YES]; // repaint the view
  // why not call setNeedsDisplay: for Full screen?
  // because toggleFullScreen calls drawRect: method internally but thats not
  // the case for mouseDown method.
}

- (void)dealloc {
  // code
  //  [text release]; //NSString is a special variable, so event if its global
  //  we don't need to release it or alloc it while using it.
  [super dealloc];
}

@end
