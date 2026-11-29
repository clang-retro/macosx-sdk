/*
 * NSTextList.h: the lists of text (10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

@class NSString;

/* The options of a list. */
enum {
	NSTextListPrependEnclosingMarker = (1 << 0)
};

/* A list of the text: its marker format and options. */
@interface NSTextList : NSObject <NSCoding, NSCopying> {
@private
	void *_retro_NSTextList_reserved[4];
}
- (id)initWithMarkerFormat:(NSString *)format options:(unsigned)mask;
- (NSString *)markerFormat;
- (unsigned)listOptions;
- (NSString *)markerForItemNumber:(int)itemNum;
@end
