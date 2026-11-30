/*
 * InstallerPane.h: a pane of an Installer section.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Installer plug-in documentation.
 */
#import <AppKit/AppKit.h>

@class InstallerSection;

/* The direction in which the user goes from pane to pane. */
typedef enum {
	InstallerDirectionForward = 0,
	InstallerDirectionBackward,
	InstallerDirectionUndefined
} InstallerSectionDirection;

@interface InstallerPane : NSObject
{
	IBOutlet NSView *contentView;
	IBOutlet NSView *initialKeyView;
	IBOutlet NSView *firstKeyView;
	IBOutlet NSView *lastKeyView;
	IBOutlet InstallerPane *nextPane;
@private
	id _private;
	void *_retro_InstallerPane_reserved[1];
}
- (id)initWithSection:(id)parent;
- (InstallerSection *)section;
- (NSView *)contentView;
- (NSView *)initialKeyView;
- (NSView *)firstKeyView;
- (NSView *)lastKeyView;
- (InstallerPane *)nextPane;
- (NSString *)title;

/* The pane gets these messages as the user enters and leaves it. */
- (void)willEnterPane:(InstallerSectionDirection)dir;
- (void)didEnterPane:(InstallerSectionDirection)dir;
- (BOOL)shouldExitPane:(InstallerSectionDirection)dir;
- (void)willExitPane:(InstallerSectionDirection)dir;
- (void)didExitPane:(InstallerSectionDirection)dir;

/* The Go Back and Continue buttons. */
- (void)setNextEnabled:(BOOL)enabled;
- (BOOL)nextEnabled;
- (void)setPreviousEnabled:(BOOL)enabled;
- (BOOL)previousEnabled;
- (BOOL)gotoNextPane;
- (BOOL)gotoPreviousPane;
@end
