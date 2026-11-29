/*
 * NSController.h: the abstract class of the Cocoa bindings
 * controllers (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/NSKeyValueBinding.h>

/* A controller that registers its editors and commits their changes. */
@interface NSController : NSObject <NSCoding> {
@private
	void *_retro_NSController_reserved[10];
}
- (void)objectDidBeginEditing:(id)editor;
- (void)objectDidEndEditing:(id)editor;
- (void)discardEditing;
- (BOOL)commitEditing;
- (void)commitEditingWithDelegate:(id)delegate didCommitSelector:(SEL)didCommitSelector contextInfo:(void *)contextInfo AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)isEditing;
@end
