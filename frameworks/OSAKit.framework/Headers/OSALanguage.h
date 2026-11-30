/*
 * OSALanguage.h: an Open Scripting Architecture language component, such as AppleScript (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published OSA Kit documentation.
 */
#import <Foundation/Foundation.h>
#include <Carbon/Carbon.h>

@class OSALanguagePrivate;

/* The features of a language (the bits of features). */
typedef enum {
	OSASupportsCompiling = 0x0002,
	OSASupportsGetSource = 0x0004,
	OSASupportsAECoercion = 0x0008,
	OSASupportsAESending = 0x0010,
	OSASupportsRecording = 0x0020,
	OSASupportsConvenience = 0x0040,
	OSASupportsDialects = 0x0080,
	OSASupportsEventHandling = 0x0100
} OSALanguageFeatures;

@interface OSALanguage : NSObject
{
@private
	OSALanguagePrivate *_private;
}
+ (NSArray *)availableLanguages;
+ (OSALanguage *)languageForName:(NSString *)name;
+ (OSALanguage *)defaultLanguage;
+ (void)setDefaultLanguage:(OSALanguage *)defaultLanguage;
- (id)initWithComponent:(Component)component;
- (ComponentInstance)componentInstance;
- (NSString *)name;
- (NSString *)info;
- (NSString *)version;
- (OSType)type;
- (OSType)subType;
- (OSType)manufacturer;
- (OSALanguageFeatures)features;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
+ (OSALanguage *)languageForScriptDataDescriptor:(NSAppleEventDescriptor *)descriptor AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)isThreadSafe AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
