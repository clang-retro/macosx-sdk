/*
 * NSTextInputContext.h: the connection between a text view and the
 * input methods of the system (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSTextInputClient.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class NSArray, NSEvent, NSString;

/* The input context of a client. */
@interface NSTextInputContext : NSObject {
@private
	void *_retro_NSTextInputContext_reserved[8];
}
/* Return the context of the first responder of the key window. */
+ (NSTextInputContext *)currentInputContext;
/* Make a context for CLIENT, which obeys NSTextInputClient. */
- (id)initWithClient:(id <NSTextInputClient>)client;
/* Return the client. */
- (id <NSTextInputClient>)client;
/* Get and set whether the context accepts glyph information. */
- (BOOL)acceptsGlyphInfo;
- (void)setAcceptsGlyphInfo:(BOOL)acceptsGlyphInfo;
/* Get and set the input sources that the client permits. */
- (NSArray *)allowedInputSourceLocales;
- (void)setAllowedInputSourceLocales:(NSArray *)locales;
/* Make the context active or inactive. */
- (void)activate;
- (void)deactivate;
/* Give EVENT to the input method. Return YES when it used the event. */
- (BOOL)handleEvent:(NSEvent *)event;
/* Discard the marked text of the input method. */
- (void)discardMarkedText;
/* Tell the input method that the character coordinates changed. */
- (void)invalidateCharacterCoordinates;
/* Return the identifiers of the keyboard input sources. */
- (NSArray *)keyboardInputSources;
/* Get and set the selected keyboard input source. */
- (NSString *)selectedKeyboardInputSource;
- (void)setSelectedKeyboardInputSource:(NSString *)source;
/* Return the localized name of the input source SOURCE. */
+ (NSString *)localizedNameForInputSource:(NSString *)inputSourceIdentifier;
@end

/* Posted when the selected keyboard input source changes. */
APPKIT_EXTERN NSString *const NSTextInputContextKeyboardSelectionDidChangeNotification AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
