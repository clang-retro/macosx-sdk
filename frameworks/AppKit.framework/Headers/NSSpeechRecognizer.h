/*
 * NSSpeechRecognizer.h: recognize spoken commands (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1030
@class NSArray, NSString;

/* Listens for the spoken commands of a list, and tells the delegate. */
@interface NSSpeechRecognizer : NSObject {
@private
	void *_retro_NSSpeechRecognizer_reserved[1];
}
- (id)init;
- (void)startListening;
- (void)stopListening;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (NSArray *)commands;
- (void)setCommands:(NSArray *)commands;
- (NSString *)displayedCommandsTitle;
- (void)setDisplayedCommandsTitle:(NSString *)title;
- (BOOL)listensInForegroundOnly;
- (void)setListensInForegroundOnly:(BOOL)flag;
- (BOOL)blocksOtherRecognizers;
- (void)setBlocksOtherRecognizers:(BOOL)flag;
@end

/* The message that the delegate of a speech recognizer gets. */
@interface NSObject (NSSpeechRecognizerDelegate)
- (void)speechRecognizer:(NSSpeechRecognizer *)sender didRecognizeCommand:(id)command;
@end
#endif
