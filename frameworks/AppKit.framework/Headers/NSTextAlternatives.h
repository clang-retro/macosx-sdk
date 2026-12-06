/*
 * NSTextAlternatives.h: the alternatives of a text range, for example
 * those of dictation (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080
@class NSArray, NSString;

/* A primary string and its alternative strings. */
@interface NSTextAlternatives : NSObject <NSSecureCoding> {
@private
	id _retro_NSTextAlternatives_reserved1;
	id _retro_NSTextAlternatives_reserved2;
}

/* Initialize with PRIMARYSTRING and ALTERNATIVESTRINGS. */
- (id)initWithPrimaryString:(NSString *)primaryString alternativeStrings:(NSArray *)alternativeStrings;

@property(readonly) NSString *primaryString;
@property(readonly) NSArray *alternativeStrings;

/* Tell the object that the user selected ALTERNATIVESTRING. */
- (void)noteSelectedAlternativeString:(NSString *)alternativeString;

@end

/* Posted when the user selects an alternative string. */
APPKIT_EXTERN NSString *const NSTextAlternativesSelectedAlternativeStringNotification AVAILABLE_MAC_OS_X_VERSION_10_8_AND_LATER;
#endif
