/*
 * appkit1014.m: use the AppKit APIs of Mac OS X 10.9 to 10.14 that the
 * macOS 11 sysroot declares: the dark appearance, stack views, visual
 * effect views, gesture recognizers, the title bar and the system colors.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <AppKit/AppKit.h>
#include <stdio.h>

/* Receives the clicks of the gesture recognizer. */
@interface ClickTarget : NSObject
- (void)clicked:(NSClickGestureRecognizer *)recognizer;
@end

@implementation ClickTarget
/* Print the location of a click. */
- (void)clicked:(NSClickGestureRecognizer *)recognizer
{
	NSPoint p = [recognizer locationInView:recognizer.view];
	printf("click at %.0f, %.0f\n", p.x, p.y);
}
@end

/* Make a window with a stack view on a visual effect view; return it. */
static NSWindow *make_window(ClickTarget *target)
{
	NSWindow *w = [[NSWindow alloc] initWithContentRect:NSMakeRect(0, 0, 320, 200)
	    styleMask:NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskFullSizeContentView
	    backing:NSBackingStoreBuffered defer:YES];
	w.titlebarAppearsTransparent = YES;
	w.titleVisibility = NSWindowTitleHidden;
	w.tabbingMode = NSWindowTabbingModeDisallowed;
	w.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];

	NSVisualEffectView *fx = [[NSVisualEffectView alloc] initWithFrame:NSMakeRect(0, 0, 320, 200)];
	fx.material = NSVisualEffectMaterialSidebar;
	fx.blendingMode = NSVisualEffectBlendingModeBehindWindow;
	fx.state = NSVisualEffectStateActive;

	NSView *a = [[NSView alloc] initWithFrame:NSMakeRect(0, 0, 40, 40)];
	NSView *b = [[NSView alloc] initWithFrame:NSMakeRect(0, 0, 40, 40)];
	a.wantsLayer = YES;
	a.layer.backgroundColor = [NSColor controlAccentColor].CGColor;
	NSStackView *stack = [NSStackView stackViewWithViews:@[a]];
	stack.orientation = NSUserInterfaceLayoutOrientationVertical;
	stack.spacing = 8.0;
	stack.distribution = NSStackViewDistributionFillEqually;
	[stack addArrangedSubview:b];
	[fx addSubview:stack];

	NSClickGestureRecognizer *click = [[NSClickGestureRecognizer alloc]
	    initWithTarget:target action:@selector(clicked:)];
	click.numberOfClicksRequired = 2;
	[fx addGestureRecognizer:click];
	[w setContentView:fx];
	return w;
}

/* Make the window and print the names of the appearances. */
int main(void)
{
	@autoreleasepool {
		[NSApplication sharedApplication];
		NSApp.appearance = nil;
		ClickTarget *target = [ClickTarget new];
		NSWindow *w = make_window(target);
		NSAppearanceName best = [NSApp.effectiveAppearance
		    bestMatchFromAppearancesWithNames:@[NSAppearanceNameAqua, NSAppearanceNameDarkAqua]];
		NSColor *colors[] = {[NSColor labelColor], [NSColor systemBlueColor],
		    [NSColor colorWithSRGBRed:0.2 green:0.4 blue:0.6 alpha:1.0]};
		printf("%s %s %zu colors\n", [best UTF8String], [w.appearance.name UTF8String],
		       sizeof colors / sizeof colors[0]);
		return 0;
	}
}
