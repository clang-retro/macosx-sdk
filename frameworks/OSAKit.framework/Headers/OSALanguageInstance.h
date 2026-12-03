/*
 * OSALanguageInstance.h: one instance of an OSA language, which scripts
 * can share (Mac OS X 10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published OSA Kit documentation.
 */
#import <Foundation/Foundation.h>
#import <OSAKit/OSALanguage.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class OSALanguageInstancePrivate;

/* An instance of a language: a component instance with its state. */
@interface OSALanguageInstance : NSObject {
@private
	OSALanguageInstancePrivate *_private;
}
/* Return a new instance of LANGUAGE. */
+ (OSALanguageInstance *)languageInstanceWithLanguage:(OSALanguage *)language;
/* Make a new instance of LANGUAGE. */
- (id)initWithLanguage:(OSALanguage *)language;
/* Return the language of the instance. */
- (OSALanguage *)language;
/* Return the component instance. */
- (ComponentInstance)componentInstance;
/* Get and set the default target of the Apple events of the scripts. */
- (NSAppleEventDescriptor *)defaultTarget;
- (void)setDefaultTarget:(NSAppleEventDescriptor *)defaultTarget;
/* Return the styled source text of a descriptor. */
- (NSAttributedString *)richTextFromDescriptor:(NSAppleEventDescriptor *)descriptor;
@end

/* The shared instance of a language (10.6). */
@interface OSALanguage (OSALanguageInstance)
/* Return the instance that the scripts of the language share. */
- (OSALanguageInstance *)sharedLanguageInstance;
@end
#endif
