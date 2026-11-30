/*
 * IKFilterUIView.h: a view that holds the controls of the inputs of a
 * Core Image filter.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Image Kit documentation.
 */
#import <AppKit/AppKit.h>
#import <QuartzCore/QuartzCore.h>

@interface IKFilterUIView : NSView
{
@private
	CIFilter *_filter;
	NSObjectController *_objectController;
	void *_reserved[4];
	void *_retro_IKFilterUIView_reserved[2];
}
+ (id)viewWithFrame:(NSRect)frameRect filter:(CIFilter *)inFilter;
- (id)initWithFrame:(NSRect)frameRect filter:(CIFilter *)inFilter;
- (CIFilter *)filter;
- (NSObjectController *)objectController;
@end
