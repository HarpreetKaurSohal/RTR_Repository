#import "ViewController.h"

@implementation ViewController
{
    UILabel *statusLabel;
}

-(void)loadView
{
    UIView *rootView = [[UIView alloc] initWithFrame:[[UIScreen mainScreen] bounds]];
    [rootView setBackgroundColor:[UIColor blackColor]];

    statusLabel = [[UILabel alloc] initWithFrame:CGRectZero];
    [statusLabel setText:@"Touch the screen"];
    [statusLabel setTextColor:[UIColor greenColor]];
    [statusLabel setBackgroundColor:[UIColor clearColor]];
    [statusLabel setTextAlignment:NSTextAlignmentCenter];
    [statusLabel setFont:[UIFont boldSystemFontOfSize:36.0f]];
    [statusLabel sizeToFit];
    [statusLabel setCenter:CGPointMake(CGRectGetMidX([rootView bounds]), CGRectGetMidY([rootView bounds]))];
    [statusLabel setAutoresizingMask:UIViewAutoresizingFlexibleTopMargin |
                                    UIViewAutoresizingFlexibleRightMargin |
                                    UIViewAutoresizingFlexibleBottomMargin |
                                    UIViewAutoresizingFlexibleLeftMargin];

    UITapGestureRecognizer *singleTapGestureRecognizer = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(onSingleTap:)];
    [singleTapGestureRecognizer setNumberOfTapsRequired:1];
    [singleTapGestureRecognizer setNumberOfTouchesRequired:1];

    UITapGestureRecognizer *doubleTapGestureRecognizer = [[UITapGestureRecognizer alloc] initWithTarget:self action:@selector(onDoubleTap:)];
    [doubleTapGestureRecognizer setNumberOfTapsRequired:2];
    [doubleTapGestureRecognizer setNumberOfTouchesRequired:1];

    [singleTapGestureRecognizer requireGestureRecognizerToFail:doubleTapGestureRecognizer];

    UISwipeGestureRecognizer *swipeGestureRecognizer = [[UISwipeGestureRecognizer alloc] initWithTarget:self action:@selector(onSwipe:)];

    UILongPressGestureRecognizer *longPressGestureRecognizer = [[UILongPressGestureRecognizer alloc] initWithTarget:self action:@selector(onLongPress:)];

    [rootView addSubview:statusLabel];
    [rootView addGestureRecognizer:singleTapGestureRecognizer];
    [rootView addGestureRecognizer:doubleTapGestureRecognizer];
    [rootView addGestureRecognizer:swipeGestureRecognizer];
    [rootView addGestureRecognizer:longPressGestureRecognizer];
    [rootView setUserInteractionEnabled:YES];

    [singleTapGestureRecognizer release];
    [doubleTapGestureRecognizer release];
    [swipeGestureRecognizer release];
    [longPressGestureRecognizer release];

    [self setView:rootView];
    [rootView release];
}

-(void)onSingleTap:(UITapGestureRecognizer *)gestureRecognizer
{
    [statusLabel setText:@"Single Tap"];
    [statusLabel sizeToFit];
    [statusLabel setCenter:CGPointMake(CGRectGetMidX([[self view] bounds]), CGRectGetMidY([[self view] bounds]))];
}

-(void)onDoubleTap:(UITapGestureRecognizer *)gestureRecognizer
{
    [statusLabel setText:@"Double Tap"];
    [statusLabel sizeToFit];
    [statusLabel setCenter:CGPointMake(CGRectGetMidX([[self view] bounds]), CGRectGetMidY([[self view] bounds]))];
}

-(void)onSwipe:(UISwipeGestureRecognizer *)gestureRecognizer
{
    [statusLabel setText:@"Swipe"];
    [statusLabel sizeToFit];
    [statusLabel setCenter:CGPointMake(CGRectGetMidX([[self view] bounds]), CGRectGetMidY([[self view] bounds]))];
}

-(void)onLongPress:(UILongPressGestureRecognizer *)gestureRecognizer
{
    if([gestureRecognizer state] == UIGestureRecognizerStateBegan)
    {
        [statusLabel setText:@"Long Press"];
        [statusLabel sizeToFit];
        [statusLabel setCenter:CGPointMake(CGRectGetMidX([[self view] bounds]), CGRectGetMidY([[self view] bounds]))];
    }
}

-(void)dealloc
{
    [statusLabel release];
    [super dealloc];
}

@end
