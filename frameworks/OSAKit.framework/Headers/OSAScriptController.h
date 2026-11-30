/*
 * OSAScriptController.h: a controller that compiles, records and runs the script of an OSAScriptView (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published OSA Kit documentation.
 */
#import <AppKit/AppKit.h>

@class OSALanguage;
@class OSAScript;
@class OSAScriptControllerPrivate;
@class OSAScriptView;

/* The states of the script of a controller. */
typedef enum {
	OSAScriptStopped,
	OSAScriptRunning,
	OSAScriptRecording
} OSAScriptState;

@interface OSAScriptController : NSController
{
@private
	IBOutlet OSAScriptView *_scriptView;
	IBOutlet NSTextView *_resultView;
	OSAScriptControllerPrivate *_private;
}
- (OSAScriptView *)scriptView;
- (void)setScriptView:(OSAScriptView *)scriptView;
- (NSTextView *)resultView;
- (void)setResultView:(NSTextView *)resultView;
- (OSAScript *)script;
- (void)setScript:(OSAScript *)script;
- (OSALanguage *)language;
- (void)setLanguage:(OSALanguage *)language;
- (OSAScriptState)scriptState;
- (BOOL)isCompiling;
- (IBAction)compileScript:(id)sender;
- (IBAction)recordScript:(id)sender;
- (IBAction)runScript:(id)sender;
- (IBAction)stopScript:(id)sender;
@end
