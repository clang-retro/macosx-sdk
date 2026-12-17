/*
 * NSExtensionContext.h: the context of an app extension, the items
 * that the host gives it, and the protocol of its principal object
 * (10.10 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 101000
@class NSArray, NSAttributedString, NSDictionary, NSError, NSString, NSURL;

/* One item that the host and the extension send to each other. */
@interface NSExtensionItem : NSObject <NSCopying, NSSecureCoding>
@property (copy) NSAttributedString *attributedTitle;
@property (copy) NSAttributedString *attributedContentText;
@property (copy) NSArray *attachments;
@property (copy) NSDictionary *userInfo;
@end

FOUNDATION_EXPORT NSString * const NSExtensionItemAttributedTitleKey;
FOUNDATION_EXPORT NSString * const NSExtensionItemAttributedContentTextKey;
FOUNDATION_EXPORT NSString * const NSExtensionItemAttachmentsKey;

/* The context in which an extension runs. */
@interface NSExtensionContext : NSObject
@property (readonly, copy) NSArray *inputItems;
- (void)completeRequestReturningItems:(NSArray *)items
		completionHandler:(void (^)(BOOL expired))completionHandler;
- (void)cancelRequestWithError:(NSError *)error;
- (void)openURL:(NSURL *)URL completionHandler:(void (^)(BOOL success))completionHandler;
@end

FOUNDATION_EXPORT NSString * const NSExtensionItemsAndErrorsKey;
FOUNDATION_EXPORT NSString * const NSExtensionHostWillEnterForegroundNotification;
FOUNDATION_EXPORT NSString * const NSExtensionJavaScriptPreprocessingResultsKey;

/* The protocol of the principal object of an extension. */
@protocol NSExtensionRequestHandling <NSObject>
- (void)beginRequestWithExtensionContext:(NSExtensionContext *)context;
@end
#endif
