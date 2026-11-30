/*
 * InstallerSection.h: a section (a step) of the Installer that a
 * plug-in adds. A section has one or more panes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Installer plug-in documentation.
 */
#import <AppKit/AppKit.h>
#import <InstallerPlugins/InstallerState.h>

@class InstallerPane;

@interface InstallerSection : NSObject
{
	IBOutlet InstallerPane *firstPane;
@private
	id _private;
}
- (NSBundle *)bundle;
- (NSString *)title;
- (InstallerPane *)firstPane;
- (BOOL)shouldLoad;
- (void)willLoadMainNib;
- (void)didLoadMainNib;
- (InstallerState *)installerState;
- (InstallerPane *)activePane;
/* A dictionary that all the plug-ins share. */
- (NSMutableDictionary *)sharedDictionary;
- (BOOL)gotoPane:(InstallerPane *)pane;
@end
