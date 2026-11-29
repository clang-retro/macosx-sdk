/*
 * NSSearchField.h: text fields for search text (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSTextField.h>
#import <AppKit/NSSearchFieldCell.h>

@class NSArray;

/* A search field: a text field with an NSSearchFieldCell. */
@interface NSSearchField : NSTextField {
@private
	void *_retro_NSSearchField_reserved[4];
}
- (void)setRecentSearches:(NSArray *)searches;
- (NSArray *)recentSearches;
- (void)setRecentsAutosaveName:(NSString *)string;
- (NSString *)recentsAutosaveName;
@end
