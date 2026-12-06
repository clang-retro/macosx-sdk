/*
 * NSPageController.h: a controller that moves between the pages of
 * content with a swipe gesture (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSViewController.h>
#import <AppKit/NSAnimation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
@class NSArray, NSMutableDictionary, NSView;
@protocol NSPageControllerDelegate;

/* How the page controller moves between pages. */
enum {
	NSPageControllerTransitionStyleStackHistory = 0,
	NSPageControllerTransitionStyleStackBook = 1,
	NSPageControllerTransitionStyleHorizontalStrip = 2
};
typedef NSInteger NSPageControllerTransitionStyle;

/* A view controller that shows the pages of its arranged objects. */
@interface NSPageController : NSViewController <NSAnimatablePropertyContainer, NSCoding> {
@private
	void *_retro_NSPageController_reserved[16];
}

@property(assign) IBOutlet id <NSPageControllerDelegate> delegate;
@property(readonly, retain) NSViewController *selectedViewController;
@property NSPageControllerTransitionStyle transitionStyle;
@property(copy) NSArray *arrangedObjects;
@property NSInteger selectedIndex;

/* Go to the page of OBJECT; record the old page in the history. */
- (void)navigateForwardToObject:(id)object;
/* Finish a transition that the delegate started. */
- (void)completeTransition;
- (IBAction)navigateBack:(id)sender;
- (IBAction)navigateForward:(id)sender;
- (IBAction)takeSelectedIndexFrom:(id)sender;

@end

/* The delegate of a page controller. */
@protocol NSPageControllerDelegate <NSObject>
@optional
/* Return the identifier of the view controller for OBJECT. */
- (NSString *)pageController:(NSPageController *)pageController identifierForObject:(id)object;
/* Return a new view controller for IDENTIFIER. */
- (NSViewController *)pageController:(NSPageController *)pageController viewControllerForIdentifier:(NSString *)identifier;
/* Return the frame of the page for OBJECT. */
- (NSRect)pageController:(NSPageController *)pageController frameForObject:(id)object;
/* Prepare VIEWCONTROLLER to show OBJECT. */
- (void)pageController:(NSPageController *)pageController prepareViewController:(NSViewController *)viewController withObject:(id)object;
/* The selection changed to OBJECT. */
- (void)pageController:(NSPageController *)pageController didTransitionToObject:(id)object;
/* A transition starts or ends. */
- (void)pageControllerWillStartLiveTransition:(NSPageController *)pageController;
- (void)pageControllerDidEndLiveTransition:(NSPageController *)pageController;
@end
#endif
