/*
 * QCPatchController.h: a controller that binds the inputs and outputs of a composition to user interface objects (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quartz Composer documentation.
 */
#import <AppKit/AppKit.h>

@interface QCPatchController : NSController
{
@private
	void *_QCPatchControllerPrivate[4];
	void *_retro_QCPatchController_reserved[1];
}
@end
