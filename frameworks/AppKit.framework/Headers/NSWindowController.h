/*
 * NSWindowController.h: the object that loads and manages a window of
 * a nib file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSResponder.h>
#import <AppKit/NSNibDeclarations.h>

@class NSArray, NSDocument, NSString, NSWindow;

/* A controller of one window. A document has one or more of them. */
@interface NSWindowController : NSResponder <NSCoding> {
@private
	void *_retro_NSWindowController_reserved[8];
}
- (id)initWithWindow:(NSWindow *)window;
- (id)initWithWindowNibName:(NSString *)windowNibName;
- (id)initWithWindowNibName:(NSString *)windowNibName owner:(id)owner;
- (id)initWithWindowNibPath:(NSString *)windowNibPath owner:(id)owner;
- (NSString *)windowNibName;
- (NSString *)windowNibPath;
- (id)owner;
- (void)setWindowFrameAutosaveName:(NSString *)name;
- (NSString *)windowFrameAutosaveName;
- (void)setShouldCascadeWindows:(BOOL)flag;
- (BOOL)shouldCascadeWindows;
- (id)document;
- (void)setDocument:(NSDocument *)document;
- (void)setDocumentEdited:(BOOL)dirtyFlag;
- (void)setShouldCloseDocument:(BOOL)flag;
- (BOOL)shouldCloseDocument;
- (void)setWindow:(NSWindow *)window;
- (NSWindow *)window;
- (void)synchronizeWindowTitleWithDocumentName;
- (NSString *)windowTitleForDocumentDisplayName:(NSString *)displayName;
- (void)close;
- (IBAction)showWindow:(id)sender;
- (BOOL)isWindowLoaded;
- (void)windowWillLoad;
- (void)windowDidLoad;
- (void)loadWindow;
@end
