/*
 * NSDocumentController.h: the object that opens, makes and tracks the
 * documents of an application.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSDate.h>
#import <AppKit/NSNibDeclarations.h>
#import <AppKit/NSUserInterfaceValidation.h>

@class NSArray, NSDocument, NSError, NSMenuItem, NSMutableDictionary,
	NSOpenPanel, NSString, NSURL, NSWindow;

/* The shared controller of the documents of the application. */
@interface NSDocumentController : NSObject <NSUserInterfaceValidations> {
@private
	void *_retro_NSDocumentController_reserved[6];
}
+ (id)sharedDocumentController;
- (id)init;
- (NSArray *)documents;
- (id)currentDocument;
- (NSString *)currentDirectory;
- (id)documentForURL:(NSURL *)absoluteURL AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)documentForWindow:(NSWindow *)window;
- (void)addDocument:(NSDocument *)document;
- (void)removeDocument:(NSDocument *)document;
- (IBAction)newDocument:(id)sender;
- (id)openUntitledDocumentAndDisplay:(BOOL)displayDocument error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)makeUntitledDocumentOfType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (IBAction)openDocument:(id)sender;
- (NSArray *)URLsFromRunningOpenPanel;
- (int)runModalOpenPanel:(NSOpenPanel *)openPanel forTypes:(NSArray *)types;
- (id)openDocumentWithContentsOfURL:(NSURL *)absoluteURL display:(BOOL)displayDocument error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)makeDocumentWithContentsOfURL:(NSURL *)absoluteURL ofType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)reopenDocumentForURL:(NSURL *)absoluteDocumentURL withContentsOfURL:(NSURL *)absoluteDocumentContentsURL error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)makeDocumentForURL:(NSURL *)absoluteDocumentURL withContentsOfURL:(NSURL *)absoluteDocumentContentsURL ofType:(NSString *)typeName error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setAutosavingDelay:(NSTimeInterval)autosavingDelay AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSTimeInterval)autosavingDelay AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (IBAction)saveAllDocuments:(id)sender;
- (BOOL)hasEditedDocuments;
- (void)reviewUnsavedDocumentsWithAlertTitle:(NSString *)title cancellable:(BOOL)cancellable delegate:(id)delegate didReviewAllSelector:(SEL)didReviewAllSelector contextInfo:(void *)contextInfo;
- (void)closeAllDocumentsWithDelegate:(id)delegate didCloseAllSelector:(SEL)didCloseAllSelector contextInfo:(void *)contextInfo;
- (void)presentError:(NSError *)error modalForWindow:(NSWindow *)window delegate:(id)delegate didPresentSelector:(SEL)didPresentSelector contextInfo:(void *)contextInfo AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)presentError:(NSError *)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSError *)willPresentError:(NSError *)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (unsigned int)maximumRecentDocumentCount;
- (IBAction)clearRecentDocuments:(id)sender;
- (void)noteNewRecentDocument:(NSDocument *)document;
- (void)noteNewRecentDocumentURL:(NSURL *)absoluteURL;
- (NSArray *)recentDocumentURLs;
- (NSString *)defaultType;
- (NSString *)typeForContentsOfURL:(NSURL *)inAbsoluteURL error:(NSError **)outError AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)documentClassNames;
- (Class)documentClassForType:(NSString *)typeName;
- (NSString *)displayNameForType:(NSString *)typeName;
- (BOOL)validateUserInterfaceItem:(id <NSValidatedUserInterfaceItem>)anItem;
- (id)openDocumentWithContentsOfFile:(NSString *)fileName display:(BOOL)display DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)openDocumentWithContentsOfURL:(NSURL *)url display:(BOOL)display DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)openUntitledDocumentOfType:(NSString *)type display:(BOOL)display DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)makeDocumentWithContentsOfFile:(NSString *)fileName ofType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)makeDocumentWithContentsOfURL:(NSURL *)url ofType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)makeUntitledDocumentOfType:(NSString *)type DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)fileNamesFromRunningOpenPanel DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
- (id)documentForFileName:(NSString *)fileName DEPRECATED_IN_MAC_OS_X_VERSION_10_4_AND_LATER;
@end
