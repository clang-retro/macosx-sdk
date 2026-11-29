/*
 * NSColorList.h: a list of named colors.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSArray, NSColor, NSString;

/* An ordered list of colors, each with a key. */
@interface NSColorList : NSObject <NSCoding> {
@private
	void *_retro_NSColorList_reserved[8];
}
+ (NSArray *)availableColorLists;
+ (NSColorList *)colorListNamed:(NSString *)name;
- (id)initWithName:(NSString *)name;
- (id)initWithName:(NSString *)name fromFile:(NSString *)path;
- (NSString *)name;
- (void)setColor:(NSColor *)color forKey:(NSString *)key;
- (void)insertColor:(NSColor *)color key:(NSString *)key atIndex:(unsigned)loc;
- (void)removeColorWithKey:(NSString *)key;
- (NSColor *)colorWithKey:(NSString *)key;
- (NSArray *)allKeys;
- (BOOL)isEditable;
- (BOOL)writeToFile:(NSString *)path;
- (void)removeFile;
@end

/* Posted when a color list changes. */
APPKIT_EXTERN NSString *NSColorListDidChangeNotification;
