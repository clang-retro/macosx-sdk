/*
 * IMServicePlugInMessage.h: a message of a service plug-in.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IMServicePlugIn documentation.
 */
#import <IMServicePlugIn/IMServicePlugInTypes.h>

/* A message: attributed text with a unique identifier. */
IMSERVICEPLUGIN_EXTERN_CLASS @interface IMServicePlugInMessage : NSObject <NSCopying, NSCoding>

/* Make a message with the given content. */
+ (id)servicePlugInMessageWithContent:(NSAttributedString *)content;

/* Make a message with the given content. */
- (id)initWithContent:(NSAttributedString *)content;

/* The unique identifier of the message. */
@property(readonly) NSString *guid;

/* The content of the message. */
@property(nonatomic, copy) NSAttributedString *content;

@end
