/*
 * NSViewController.h: the object that loads and manages a view of a
 * nib file (10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSResponder.h>
#import <AppKit/NSNibDeclarations.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSBundle, NSString, NSView;

/* A controller of one view. */
@interface NSViewController : NSResponder {
@private
	void *_retro_NSViewController_reserved[11];
}
- (id)initWithNibName:(NSString *)nibNameOrNil bundle:(NSBundle *)nibBundleOrNil;
- (void)setRepresentedObject:(id)representedObject;
- (id)representedObject;
- (void)setTitle:(NSString *)title;
- (NSString *)title;
- (NSView *)view;
- (void)loadView;
- (NSString *)nibName;
- (NSBundle *)nibBundle;
- (void)setView:(NSView *)view;
- (void)commitEditingWithDelegate:(id)delegate didCommitSelector:(SEL)didCommitSelector contextInfo:(void *)contextInfo;
- (BOOL)commitEditing;
- (void)discardEditing;
@end
#endif
