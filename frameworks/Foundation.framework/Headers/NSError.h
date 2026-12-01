/*
 * NSError.h: errors (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSDictionary, NSArray, NSString;

/* The error domains. */
FOUNDATION_EXPORT NSString * const NSCocoaErrorDomain AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
FOUNDATION_EXPORT NSString * const NSPOSIXErrorDomain;
FOUNDATION_EXPORT NSString * const NSOSStatusErrorDomain;
FOUNDATION_EXPORT NSString * const NSMachErrorDomain;

/* The keys of the user information dictionary. */
FOUNDATION_EXPORT NSString * const NSUnderlyingErrorKey;
FOUNDATION_EXPORT NSString * const NSLocalizedDescriptionKey;
FOUNDATION_EXPORT NSString * const NSLocalizedFailureReasonErrorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
FOUNDATION_EXPORT NSString * const NSLocalizedRecoverySuggestionErrorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
FOUNDATION_EXPORT NSString * const NSLocalizedRecoveryOptionsErrorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
FOUNDATION_EXPORT NSString * const NSRecoveryAttempterErrorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
FOUNDATION_EXPORT NSString * const NSStringEncodingErrorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
FOUNDATION_EXPORT NSString * const NSURLErrorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
FOUNDATION_EXPORT NSString * const NSFilePathErrorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
FOUNDATION_EXPORT NSString * const NSHelpAnchorErrorKey AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;

/* An error: a domain, a code and a dictionary of more information. */
@interface NSError : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_reserved;
	NSInteger _retro_code;
	NSString *_retro_domain;
	NSDictionary *_retro_userInfo;
}
- (id)initWithDomain:(NSString *)domain code:(NSInteger)code userInfo:(NSDictionary *)dict;
+ (id)errorWithDomain:(NSString *)domain code:(NSInteger)code userInfo:(NSDictionary *)dict;
- (NSString *)domain;
- (NSInteger)code;
- (NSDictionary *)userInfo;
- (NSString *)localizedDescription;
- (NSString *)localizedFailureReason AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)localizedRecoverySuggestion AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)localizedRecoveryOptions AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)recoveryAttempter AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (NSString *)helpAnchor;
#endif
@end

/* The methods of an object that tries to recover from an error. */
@interface NSObject (NSErrorRecoveryAttempting)
- (void)attemptRecoveryFromError:(NSError *)error optionIndex:(NSUInteger)recoveryOptionIndex delegate:(id)delegate didRecoverSelector:(SEL)didRecoverSelector contextInfo:(void *)contextInfo;
- (BOOL)attemptRecoveryFromError:(NSError *)error optionIndex:(NSUInteger)recoveryOptionIndex;
@end
