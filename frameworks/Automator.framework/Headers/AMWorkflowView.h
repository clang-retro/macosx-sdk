/*
 * AMWorkflowView.h: a view that shows the actions of a workflow (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Automator documentation.
 */
#import <AppKit/AppKit.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class AMWorkflowController;

@interface AMWorkflowView : NSView
{
@private
	id _signpost;
	id _reserved[4];
	void *_retro_AMWorkflowView_reserved[12];
}
- (BOOL)isEditable;
- (void)setEditable:(BOOL)flag;
- (AMWorkflowController *)workflowController;
@end
#endif
