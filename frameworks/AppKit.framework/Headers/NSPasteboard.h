/*
 * NSPasteboard.h: the pasteboards of the clipboard, of drags and of
 * the other services.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSData, NSDictionary, NSString;

/* The types of the data on a pasteboard. */
APPKIT_EXTERN NSString *NSStringPboardType;
APPKIT_EXTERN NSString *NSFilenamesPboardType;
APPKIT_EXTERN NSString *NSPostScriptPboardType;
APPKIT_EXTERN NSString *NSTIFFPboardType;
APPKIT_EXTERN NSString *NSRTFPboardType;
APPKIT_EXTERN NSString *NSTabularTextPboardType;
APPKIT_EXTERN NSString *NSFontPboardType;
APPKIT_EXTERN NSString *NSRulerPboardType;
APPKIT_EXTERN NSString *NSFileContentsPboardType;
APPKIT_EXTERN NSString *NSColorPboardType;
APPKIT_EXTERN NSString *NSRTFDPboardType;
APPKIT_EXTERN NSString *NSHTMLPboardType;
APPKIT_EXTERN NSString *NSPICTPboardType;
APPKIT_EXTERN NSString *NSURLPboardType;
APPKIT_EXTERN NSString *NSPDFPboardType;
APPKIT_EXTERN NSString *NSVCardPboardType;
APPKIT_EXTERN NSString *NSFilesPromisePboardType AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
APPKIT_EXTERN NSString *NSInkTextPboardType AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
APPKIT_EXTERN NSString *NSDataLinkPboardType;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
APPKIT_EXTERN NSString *NSMultipleTextSelectionPboardType AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* The names of the standard pasteboards. */
APPKIT_EXTERN NSString *NSGeneralPboard;
APPKIT_EXTERN NSString *NSFontPboard;
APPKIT_EXTERN NSString *NSRulerPboard;
APPKIT_EXTERN NSString *NSFindPboard;
APPKIT_EXTERN NSString *NSDragPboard;

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The options of the writing protocol. */
enum {
	NSPasteboardWritingPromised = 1 << 9
};
typedef NSUInteger NSPasteboardWritingOptions;

/* The options of the reading protocol. */
enum {
	NSPasteboardReadingAsData = 0,
	NSPasteboardReadingAsString = 1 << 0,
	NSPasteboardReadingAsPropertyList = 1 << 1,
	NSPasteboardReadingAsKeyedArchive = 1 << 2
};
typedef NSUInteger NSPasteboardReadingOptions;

@class NSPasteboard;

/* An object that can write itself to a pasteboard (10.6). */
@protocol NSPasteboardWriting <NSObject>
@required
/* Return the types that the object writes to PASTEBOARD. */
- (NSArray *)writableTypesForPasteboard:(NSPasteboard *)pasteboard;
/* Return the value of the object for TYPE: data, a string or a
   property list. */
- (id)pasteboardPropertyListForType:(NSString *)type;
@optional
/* Return the options of TYPE, for example NSPasteboardWritingPromised. */
- (NSPasteboardWritingOptions)writingOptionsForType:(NSString *)type pasteboard:(NSPasteboard *)pasteboard;
@end

/* An object that can make itself from a pasteboard (10.6). */
@protocol NSPasteboardReading <NSObject>
@required
/* Return the types that the class reads from PASTEBOARD. */
+ (NSArray *)readableTypesForPasteboard:(NSPasteboard *)pasteboard;
@optional
/* Return how the class reads the value of TYPE. */
+ (NSPasteboardReadingOptions)readingOptionsForType:(NSString *)type pasteboard:(NSPasteboard *)pasteboard;
/* Make the object from PROPERTYLIST, the value of TYPE. */
- (id)initWithPasteboardPropertyList:(id)propertyList ofType:(NSString *)type;
@end
#endif

/* A pasteboard. */
@interface NSPasteboard : NSObject {
@private
	void *_retro_NSPasteboard_reserved[11];
}
+ (NSPasteboard *)generalPasteboard;
+ (NSPasteboard *)pasteboardWithName:(NSString *)name;
+ (NSPasteboard *)pasteboardWithUniqueName;
- (NSString *)name;
- (void)releaseGlobally;
- (int)declareTypes:(NSArray *)newTypes owner:(id)newOwner;
- (int)addTypes:(NSArray *)newTypes owner:(id)newOwner;
- (int)changeCount;
- (NSArray *)types;
- (NSString *)availableTypeFromArray:(NSArray *)types;
- (BOOL)setData:(NSData *)data forType:(NSString *)dataType;
- (NSData *)dataForType:(NSString *)dataType;
- (BOOL)setPropertyList:(id)plist forType:(NSString *)dataType;
- (id)propertyListForType:(NSString *)dataType;
- (BOOL)setString:(NSString *)string forType:(NSString *)dataType;
- (NSString *)stringForType:(NSString *)dataType;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* Remove the contents and give the pasteboard a new change count.
   Return the change count (10.6). */
- (NSInteger)clearContents AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Write OBJECTS, which obey NSPasteboardWriting (10.6). */
- (BOOL)writeObjects:(NSArray *)objects AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Read the objects of CLASSARRAY from the pasteboard (10.6). */
- (NSArray *)readObjectsForClasses:(NSArray *)classArray options:(NSDictionary *)options AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Return the items of the pasteboard (10.6). */
- (NSArray *)pasteboardItems AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Return the index of PASTEBOARDITEM, or NSNotFound (10.6). */
- (NSUInteger)indexOfPasteboardItem:(id)pasteboardItem AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Return YES when an item has a type of TYPES (10.6). */
- (BOOL)canReadItemWithDataConformingToTypes:(NSArray *)types AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
/* Return YES when the pasteboard can make an object of CLASSARRAY (10.6). */
- (BOOL)canReadObjectForClasses:(NSArray *)classArray options:(NSDictionary *)options AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif
@end

/* The pasteboard types for the contents and the names of files of a
   file type, and back. */
APPKIT_EXTERN NSString *NSCreateFilenamePboardType(NSString *fileType);
APPKIT_EXTERN NSString *NSCreateFileContentsPboardType(NSString *fileType);
APPKIT_EXTERN NSString *NSGetFileType(NSString *pboardType);
APPKIT_EXTERN NSArray *NSGetFileTypes(NSArray *pboardTypes);

#import <Foundation/NSURL.h>

/* The URL of a pasteboard. In 10.6 and later, NSURL and NSString also
   write themselves to a pasteboard and read themselves from it. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@interface NSURL (NSPasteboardSupport) <NSPasteboardWriting, NSPasteboardReading>
#else
@interface NSURL (NSPasteboardSupport)
#endif
/* Return the URL on PASTEBOARD, or nil. */
+ (NSURL *)URLFromPasteboard:(NSPasteboard *)pasteBoard;
/* Write the URL to PASTEBOARD. */
- (void)writeToPasteboard:(NSPasteboard *)pasteBoard;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@interface NSString (NSPasteboardSupport) <NSPasteboardWriting, NSPasteboardReading>
@end
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The uniform type identifiers of the pasteboard types (10.6). */
APPKIT_EXTERN NSString *const NSPasteboardTypeString AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypePDF AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypeTIFF AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypePNG AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypeRTF AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypeRTFD AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypeHTML AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypeTabularText AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypeFont AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypeRuler AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypeColor AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypeSound AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypeMultipleTextSelection AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardTypeFindPanelSearchOptions AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;

/* The options of the URL reading methods (10.6). */
APPKIT_EXTERN NSString *const NSPasteboardURLReadingFileURLsOnlyKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
APPKIT_EXTERN NSString *const NSPasteboardURLReadingContentsConformToTypesKey AVAILABLE_MAC_OS_X_VERSION_10_6_AND_LATER;
#endif

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
/* The pasteboard type of the options of a text finder (10.7). */
APPKIT_EXTERN NSString *const NSPasteboardTypeTextFinderOptions AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
#endif
