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

-(void)viewWillAppear:(BOOL)animated
{
    [super viewWillAppear:animated];
    [glView startDisplayLink];
}

-(void)viewWillDisappear:(BOOL)animated
{
    [glView stopDisplayLink];
    [super viewWillDisappear:animated];
}

-(void)dealloc
{
    [glView release];
    [super dealloc];
}

@end
