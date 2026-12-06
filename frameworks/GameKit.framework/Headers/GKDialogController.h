/*
 * GKDialogController.h: the controller that shows the GameKit view controllers in a sheet.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published GameKit documentation.
 */
#import <AppKit/AppKit.h>
#import <GameKit/GKDefines.h>

/* A view controller that the dialog controller can show. */
@protocol GKViewController
@end

/* Shows a GameKit view controller in a sheet of a window. */
NS_CLASS_AVAILABLE_GK(10_8, NA)
@interface GKDialogController : NSResponder

/* Return the dialog controller of the application. */
+ (GKDialogController *)sharedDialogController;

@property(assign) IBOutlet NSWindow *parentWindow;

/* Show VIEWCONTROLLER; return NO when it cannot be shown. */
- (BOOL)presentViewController:(NSViewController <GKViewController> *)viewController;
/* Remove the view controller from the screen. */
- (IBAction)dismiss:(id)sender;

@end
