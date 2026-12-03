#import "ViewController.h"

#import "GLESView.h"

@implementation ViewController
{
    GLESView *view;
}

-(void)loadView
{
    view = [[GLESView alloc] initWithFrame:[[UIScreen mainScreen] bounds]];
    [view awakeFromNib];
    [self setView:view];
}

-(void)viewWillAppear:(BOOL)animated
{
    [super viewWillAppear:animated];
    [view startDisplayLink];
}

-(void)viewWillDisappear:(BOOL)animated
{
    [view stopDisplayLink];
    [super viewWillDisappear:animated];
}

-(void)dealloc
{
    [view release];
    [super dealloc];
}

@end
