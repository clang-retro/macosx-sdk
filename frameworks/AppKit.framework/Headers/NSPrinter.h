/*
 * NSPrinter.h: a printer and its features.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSDictionary, NSString;

/* The answers of -statusForTable:. */
typedef enum {
	NSPrinterTableOK = 0,
	NSPrinterTableNotFound = 1,
	NSPrinterTableError = 2
} NSPrinterTableStatus;

/* A printer. */
@interface NSPrinter : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSPrinter_reserved[11];
}
+ (NSArray *)printerNames;
+ (NSArray *)printerTypes AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
+ (NSPrinter *)printerWithName:(NSString *)name;
+ (NSPrinter *)printerWithType:(NSString *)type AVAILABLE_MAC_OS_X_VERSION_10_2_AND_LATER;
- (NSString *)name;
- (NSString *)type;
- (int)languageLevel;
- (NSSize)pageSizeForPaper:(NSString *)paperName;
- (NSPrinterTableStatus)statusForTable:(NSString *)tableName;
- (BOOL)isKey:(NSString *)key inTable:(NSString *)table;
- (BOOL)booleanForKey:(NSString *)key inTable:(NSString *)table;
- (float)floatForKey:(NSString *)key inTable:(NSString *)table;
- (int)intForKey:(NSString *)key inTable:(NSString *)table;
- (NSRect)rectForKey:(NSString *)key inTable:(NSString *)table;
- (NSSize)sizeForKey:(NSString *)key inTable:(NSString *)table;
- (NSString *)stringForKey:(NSString *)key inTable:(NSString *)table;
- (NSArray *)stringListForKey:(NSString *)key inTable:(NSString *)table;
- (NSDictionary *)deviceDescription;
@end
