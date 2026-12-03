#import "ViewController.h"

#import "GLESView.h"

@implementation ViewController
{
    GLESView *glView;
}

-(void)loadView
{
    glView = [[GLESView alloc] initWithFrame:[[UIScreen mainScreen] bounds]];
    [self setView:glView];
}

-(void)dealloc
{
    [glView release];
    [super dealloc];
}

@end
