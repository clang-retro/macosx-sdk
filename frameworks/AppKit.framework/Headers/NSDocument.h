/*
 * NSDocument.h: the document of a document-based application.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/NSNibDeclarations.h>
#import <AppKit/NSUserInterfaceValidation.h>

@class NSArray, NSData, NSDate, NSDictionary, NSError, NSFileWrapper,
	NSMenuItem, NSPageLayout, NSPrintInfo, NSPrintOperation, NSSavePanel,
	NSString, NSUndoManager, NSURL, NSView, NSWindow, NSWindowController;

/* The kinds of a change to a document. */
typedef enum _NSDocumentChangeType {
	NSChangeDone = 0,
	NSChangeUndone = 1,
	NSChangeCleared = 2,
	NSChangeReadOtherContents = 3,
	NSChangeAutosaved = 4
} NSDocumentChangeType;

/* The kinds of a save operation. */
typedef enum _NSSaveOperationType {
	NSSaveOperation = 0,
	NSSaveAsOperation = 1,
	NSSaveToOperation = 2,
	NSAutosaveOperation = 3
} NSSaveOperationType;

/* A document: its data, its file and its windows. Subclass it. */
@interface NSDocument : NSObject <NSUserInterfaceValidations> {
@private
	void *_retro_NSDocument_reserved[12];
}
- (id)init;
- (id)initWithType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)initWithContentsOfURL:(NSURL *)absoluteURL ofType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)initForURL:(NSURL *)absoluteDocumentURL withContentsOfURL:(NSURL *)absoluteDocumentContentsURL ofType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setFileType:(NSString *)typeName;
- (NSString *)fileType;
- (void)setFileURL:(NSURL *)absoluteURL AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSURL *)fileURL AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setFileModificationDate:(NSDate *)modificationDate AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSDate *)fileModificationDate AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (IBAction)revertDocumentToSaved:(id)sender;
- (BOOL)revertToContentsOfURL:(NSURL *)absoluteURL ofType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)readFromURL:(NSURL *)absoluteURL ofType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)readFromFileWrapper:(NSFileWrapper *)fileWrapper ofType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)readFromData:(NSData *)data ofType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)writeToURL:(NSURL *)absoluteURL ofType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFileWrapper *)fileWrapperOfType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSData *)dataOfType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)writeSafelyToURL:(NSURL *)absoluteURL ofType:(NSString *)typeName forSaveOperation:(NSSaveOperationType)saveOperation error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)writeToURL:(NSURL *)absoluteURL ofType:(NSString *)typeName forSaveOperation:(NSSaveOperationType)saveOperation originalContentsURL:(NSURL *)absoluteOriginalContentsURL error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSDictionary *)fileAttributesToWriteToURL:(NSURL *)absoluteURL ofType:(NSString *)typeName forSaveOperation:(NSSaveOperationType)saveOperation originalContentsURL:(NSURL *)absoluteOriginalContentsURL error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)keepBackupFile;
- (IBAction)saveDocument:(id)sender;
- (IBAction)saveDocumentAs:(id)sender;
- (IBAction)saveDocumentTo:(id)sender;
- (void)saveDocumentWithDelegate:(id)delegate didSaveSelector:(SEL)didSaveSelector contextInfo:(void *)contextInfo;
- (void)runModalSavePanelForSaveOperation:(NSSaveOperationType)saveOperation delegate:(id)delegate didSaveSelector:(SEL)didSaveSelector contextInfo:(void *)contextInfo;
- (BOOL)shouldRunSavePanelWithAccessoryView;
- (BOOL)prepareSavePanel:(NSSavePanel *)savePanel;
- (BOOL)fileNameExtensionWasHiddenInLastRunSavePanel;
- (NSString *)fileTypeFromLastRunSavePanel;
- (void)saveToURL:(NSURL *)absoluteURL ofType:(NSString *)typeName forSaveOperation:(NSSaveOperationType)saveOperation delegate:(id)delegate didSaveSelector:(SEL)didSaveSelector contextInfo:(void *)contextInfo AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)saveToURL:(NSURL *)absoluteURL ofType:(NSString *)typeName forSaveOperation:(NSSaveOperationType)saveOperation error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)hasUnautosavedChanges AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)autosaveDocumentWithDelegate:(id)delegate didAutosaveSelector:(SEL)didAutosaveSelector contextInfo:(void *)contextInfo AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)autosavingFileType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setAutosavedContentsFileURL:(NSURL *)absoluteURL AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSURL *)autosavedContentsFileURL AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)canCloseDocumentWithDelegate:(id)delegate shouldCloseSelector:(SEL)shouldCloseSelector contextInfo:(void *)contextInfo;
- (void)close;
- (IBAction)runPageLayout:(id)sender;
- (void)runModalPageLayoutWithPrintInfo:(NSPrintInfo *)printInfo delegate:(id)delegate didRunSelector:(SEL)didRunSelector contextInfo:(void *)contextInfo;
- (BOOL)preparePageLayout:(NSPageLayout *)pageLayout;
- (BOOL)shouldChangePrintInfo:(NSPrintInfo *)newPrintInfo;
- (void)setPrintInfo:(NSPrintInfo *)printInfo;
- (NSPrintInfo *)printInfo;
- (IBAction)printDocument:(id)sender;
- (void)printDocumentWithSettings:(NSDictionary *)printSettings showPrintPanel:(BOOL)showPrintPanel delegate:(id)delegate didPrintSelector:(SEL)didPrintSelector contextInfo:(void *)contextInfo AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSPrintOperation *)printOperationWithSettings:(NSDictionary *)printSettings error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)runModalPrintOperation:(NSPrintOperation *)printOperation delegate:(id)delegate didRunSelector:(SEL)didRunSelector contextInfo:(void *)contextInfo;
- (BOOL)isDocumentEdited;
- (void)updateChangeCount:(NSDocumentChangeType)change;
- (void)setUndoManager:(NSUndoManager *)undoManager;
- (NSUndoManager *)undoManager;
- (void)setHasUndoManager:(BOOL)hasUndoManager;
- (BOOL)hasUndoManager;
- (void)presentError:(NSError *)error modalForWindow:(NSWindow *)window delegate:(id)delegate didPresentSelector:(SEL)didPresentSelector contextInfo:(void *)contextInfo AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)presentError:(NSError *)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSError *)willPresentError:(NSError *)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)makeWindowControllers;
- (NSString *)windowNibName;
- (void)windowControllerWillLoadNib:(NSWindowController *)windowController;
- (void)windowControllerDidLoadNib:(NSWindowController *)windowController;
- (void)setWindow:(NSWindow *)window;
- (void)addWindowController:(NSWindowController *)windowController;
- (void)removeWindowController:(NSWindowController *)windowController;
- (void)showWindows;
- (NSArray *)windowControllers;
- (void)shouldCloseWindowController:(NSWindowController *)windowController delegate:(id)delegate shouldCloseSelector:(SEL)shouldCloseSelector contextInfo:(void *)contextInfo;
- (NSString *)displayName;
- (NSWindow *)windowForSheet;
+ (NSArray *)readableTypes;
+ (NSArray *)writableTypes;
+ (BOOL)isNativeType:(NSString *)type;
- (NSArray *)writableTypesForSaveOperation:(NSSaveOperationType)saveOperation;
- (NSString *)fileNameExtensionForType:(NSString *)typeName saveOperation:(NSSaveOperationType)saveOperation AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)validateUserInterfaceItem:(id <NSValidatedUserInterfaceItem>)anItem;
- (NSData *)dataRepresentationOfType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSDictionary *)fileAttributesToWriteToFile:(NSString *)fullDocumentPath ofType:(NSString *)documentTypeName saveOperation:(NSSaveOperationType)saveOperationType DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)fileName DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSFileWrapper *)fileWrapperRepresentationOfType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)initWithContentsOfFile:(NSString *)absolutePath ofType:(NSString *)typeName DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)initWithContentsOfURL:(NSURL *)absoluteURL ofType:(NSString *)typeName DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)loadDataRepresentation:(NSData *)data ofType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)loadFileWrapperRepresentation:(NSFileWrapper *)wrapper ofType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)readFromFile:(NSString *)fileName ofType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)readFromURL:(NSURL *)url ofType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)revertToSavedFromFile:(NSString *)fileName ofType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)revertToSavedFromURL:(NSURL *)url ofType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setFileName:(NSString *)fileName DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)writeToFile:(NSString *)fileName ofType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)writeToURL:(NSURL *)url ofType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)saveToFile:(NSString *)fileName saveOperation:(NSSaveOperationType)saveOperation delegate:(id)delegate didSaveSelector:(SEL)didSaveSelector contextInfo:(void *)contextInfo DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
@end
