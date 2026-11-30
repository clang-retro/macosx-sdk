/*
 * AMWorkflowController.h: a controller that runs a workflow and shows it in a workflow view (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Automator documentation.
 */
#import <AppKit/AppKit.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class AMAction;
@class AMWorkflow;
@class AMWorkflowView;

@interface AMWorkflowController : NSController
{
@private
	AMWorkflow *_workflow;
	AMWorkflowView *_workflowView;
	id _delegate;
	id _reserved[4];
	void *_retro_AMWorkflowController_reserved[6];
}
- (AMWorkflow *)workflow;
- (void)setWorkflow:(AMWorkflow *)workflow;
- (AMWorkflowView *)workflowView;
- (void)setWorkflowView:(AMWorkflowView *)view;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (BOOL)canRun;
- (BOOL)isRunning;
- (IBAction)run:(id)sender;
- (IBAction)stop:(id)sender;
@end

/* The methods of the delegate of a workflow controller. All of them are optional. */
@interface NSObject (AMWorkflowControllerDelegate)
- (void)workflowControllerWillRun:(AMWorkflowController *)controller;
- (void)workflowControllerWillStop:(AMWorkflowController *)controller;
- (void)workflowControllerDidRun:(AMWorkflowController *)controller;
- (void)workflowControllerDidStop:(AMWorkflowController *)controller;
- (void)workflowController:(AMWorkflowController *)controller willRunAction:(AMAction *)action;
- (void)workflowController:(AMWorkflowController *)controller didRunAction:(AMAction *)action;
- (void)workflowController:(AMWorkflowController *)controller didError:(NSError *)error;
@end
#endif
