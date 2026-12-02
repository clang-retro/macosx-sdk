/*
 * NSPasteboardItem.h: one item on a pasteboard, with data in more
 * than one type (10.6 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSPasteboard.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@class NSArray, NSData, NSString;
@protocol NSPasteboardItemDataProvider;

/* One item on a pasteboard. */
@interface NSPasteboardItem : NSObject <NSPasteboardWriting, NSPasteboardReading> {
@private
	void *_retro_NSPasteboardItem_reserved[4];
}
/* Return the types of the item. */
- (NSArray *)types;
/* Return the first type of TYPES that the item has, or nil. */
- (NSString *)availableTypeFromArray:(NSArray *)types;
/* Promise data of TYPES that DATAPROVIDER gives later. */
- (BOOL)setDataProvider:(id <NSPasteboardItemDataProvider>)dataProvider forTypes:(NSArray *)types;
/* Set the value of TYPE as data, as a string or as a property list. */
- (BOOL)setData:(NSData *)data forType:(NSString *)type;
- (BOOL)setString:(NSString *)string forType:(NSString *)type;
- (BOOL)setPropertyList:(id)propertyList forType:(NSString *)type;
/* Return the value of TYPE as data, as a string or as a property list. */
- (NSData *)dataForType:(NSString *)type;
- (NSString *)stringForType:(NSString *)type;
- (id)propertyListForType:(NSString *)type;
@end

/* The object that gives the promised data of a pasteboard item. */
@protocol NSPasteboardItemDataProvider <NSObject>
/* Put the data of TYPE on ITEM of PASTEBOARD. */
- (void)pasteboard:(NSPasteboard *)pasteboard item:(NSPasteboardItem *)item provideDataForType:(NSString *)type;
@optional
/* Tell the provider that PASTEBOARD does not need its data now. */
- (void)pasteboardFinishedWithDataProvider:(NSPasteboard *)pasteboard;
@end
#endif
