/*
 * QLPreviewItem.h: the protocol of an item that Quick Look can show
 * (Mac OS X 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Quick Look documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* An item that a preview panel or a preview view shows. */
@protocol QLPreviewItem <NSObject>
@required
- (NSURL *)previewItemURL;
@optional
- (NSString *)previewItemTitle;
- (id)previewItemDisplayState;
@end

/* A file URL is a preview item. */
@interface NSURL (QLPreviewConvenienceAdditions) <QLPreviewItem>
@end
#endif
