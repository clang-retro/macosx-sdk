/*
 * AMBundleAction.h: an action that is a loadable bundle with a nib file (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Automator documentation.
 */
#import <AppKit/AppKit.h>
#import <Automator/AMAction.h>

@interface AMBundleAction : AMAction <NSCoding, NSCopying>
{
@private
	IBOutlet NSView *_view;
	NSBundle *_bundle;
	NSArray *_topLevelObjects;
	NSMutableDictionary *_parameters;
	id _bundleReserved;
	id _bundleReserved2;
	id _bundleReserved3;
	id _bundleReserved4;
}
- (void)awakeFromBundle;
- (BOOL)hasView;
- (NSView *)view;
- (NSBundle *)bundle;
- (NSMutableDictionary *)parameters;
- (void)setParameters:(NSMutableDictionary *)newParameters;
@end
