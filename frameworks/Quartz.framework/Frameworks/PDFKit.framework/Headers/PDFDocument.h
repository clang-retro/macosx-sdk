/*
 * PDFDocument.h: a PDF document: its pages, outline, attributes and text search (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published PDF Kit documentation.
 */
#import <AppKit/AppKit.h>
#include <ApplicationServices/ApplicationServices.h>

@class PDFDocumentPrivateVars;
@class PDFOutline;
@class PDFPage;
@class PDFSelection;

/* The notifications of a document. */
extern NSString *PDFDocumentDidUnlockNotification;
extern NSString *PDFDocumentDidBeginFindNotification;
extern NSString *PDFDocumentDidEndFindNotification;
extern NSString *PDFDocumentDidBeginPageFindNotification;
extern NSString *PDFDocumentDidEndPageFindNotification;
extern NSString *PDFDocumentDidFindMatchNotification;
extern NSString *PDFDocumentDidBeginWriteNotification;
extern NSString *PDFDocumentDidEndWriteNotification;
extern NSString *PDFDocumentDidBeginPageWriteNotification;
extern NSString *PDFDocumentDidEndPageWriteNotification;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
/* The keys of the document attributes (Mac OS X 10.5 and later). */
extern NSString *PDFDocumentTitleAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *PDFDocumentAuthorAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *PDFDocumentSubjectAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *PDFDocumentCreatorAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *PDFDocumentProducerAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *PDFDocumentCreationDateAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *PDFDocumentModificationDateAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
extern NSString *PDFDocumentKeywordsAttribute AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

@interface PDFDocument : NSObject <NSCopying>
{
@private
	PDFDocumentPrivateVars *_pdfPriv;
}
- (id)initWithURL:(NSURL *)url;
- (id)initWithData:(NSData *)data;
- (NSURL *)documentURL;
- (CGPDFDocumentRef)documentRef;
- (NSDictionary *)documentAttributes;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setDocumentAttributes:(NSDictionary *)attributes AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (int)majorVersion;
- (int)minorVersion;

/* Security. */
- (BOOL)isEncrypted;
- (BOOL)isLocked;
- (BOOL)unlockWithPassword:(NSString *)password;
- (BOOL)allowsPrinting;
- (BOOL)allowsCopying;

- (NSString *)string;
- (void)setDelegate:(id)anObject;
- (id)delegate;

/* Writing. */
- (NSData *)dataRepresentation;
- (BOOL)writeToFile:(NSString *)path;
- (BOOL)writeToFile:(NSString *)path withOptions:(NSDictionary *)options;
- (BOOL)writeToURL:(NSURL *)url;
- (BOOL)writeToURL:(NSURL *)url withOptions:(NSDictionary *)options;

/* The outline. */
- (PDFOutline *)outlineRoot;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)setOutlineRoot:(PDFOutline *)outline AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (PDFOutline *)outlineItemForSelection:(PDFSelection *)selection AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Pages. */
- (unsigned)pageCount;
- (PDFPage *)pageAtIndex:(unsigned)index;
- (unsigned)indexForPage:(PDFPage *)page;
- (void)insertPage:(PDFPage *)page atIndex:(unsigned)index;
- (void)removePageAtIndex:(unsigned)index;
- (void)exchangePageAtIndex:(unsigned)indexA withPageAtIndex:(unsigned)indexB;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (Class)pageClass AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Find. The options are the options of NSString compare (NSCaseInsensitiveSearch). */
- (NSArray *)findString:(NSString *)string withOptions:(int)options;
- (void)beginFindString:(NSString *)string withOptions:(int)options;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)beginFindStrings:(NSArray *)strings withOptions:(int)options AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
- (PDFSelection *)findString:(NSString *)string fromSelection:(PDFSelection *)selection withOptions:(int)options;
- (BOOL)isFinding;
- (void)cancelFindString;

/* Selections. */
- (PDFSelection *)selectionForEntireDocument;
- (PDFSelection *)selectionFromPage:(PDFPage *)startPage atPoint:(NSPoint)startPoint toPage:(PDFPage *)endPage atPoint:(NSPoint)endPoint;
- (PDFSelection *)selectionFromPage:(PDFPage *)startPage atCharacterIndex:(unsigned)startCharacter toPage:(PDFPage *)endPage atCharacterIndex:(unsigned)endCharacter;
@end

/* The methods of the delegate of a document. All of them are optional. */
@interface NSObject (PDFDocumentDelegate)
- (void)didMatchString:(PDFSelection *)instance;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (Class)classForPage;
#endif
@end

/* The notification methods of the delegate. */
@interface NSObject (PDFDocumentNotifications)
- (void)documentDidUnlock:(NSNotification *)notification;
- (void)documentDidBeginDocumentFind:(NSNotification *)notification;
- (void)documentDidEndDocumentFind:(NSNotification *)notification;
- (void)documentDidBeginPageFind:(NSNotification *)notification;
- (void)documentDidEndPageFind:(NSNotification *)notification;
- (void)documentDidFindMatch:(NSNotification *)notification;
@end
