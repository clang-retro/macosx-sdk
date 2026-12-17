/*
 * PHContentEditingController.h: the protocol that the view controller
 * of a photo editing extension obeys (macOS 10.11 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos UI documentation.
 */
#import <Foundation/Foundation.h>
#import <Photos/Photos.h>

/* The methods that the host calls on a photo editing extension. */
@protocol PHContentEditingController <NSObject>
- (BOOL)canHandleAdjustmentData:(PHAdjustmentData *)adjustmentData;
- (void)startContentEditingWithInput:(PHContentEditingInput *)contentEditingInput
		placeholderImage:(NSImage *)placeholderImage;
- (void)finishContentEditingWithCompletionHandler:(void (^)(PHContentEditingOutput *output))completionHandler;
- (void)cancelContentEditing;
@property (readonly) BOOL shouldShowCancelConfirmation;
@end
