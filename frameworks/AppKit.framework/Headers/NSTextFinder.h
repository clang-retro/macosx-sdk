/*
 * NSTextFinder.h: the find bar and the incremental search of a text
 * view or of other content (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSRange.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSArray, NSString, NSView;
@protocol NSTextFinderClient, NSTextFinderBarContainer;

/* The actions of -performAction:, the tags of the find menu items. */
enum {
	NSTextFinderActionShowFindInterface = 1,
	NSTextFinderActionNextMatch = 2,
	NSTextFinderActionPreviousMatch = 3,
	NSTextFinderActionReplaceAll = 4,
	NSTextFinderActionReplace = 5,
	NSTextFinderActionReplaceAndFind = 6,
	NSTextFinderActionSetSearchString = 7,
	NSTextFinderActionReplaceAllInSelection = 8,
	NSTextFinderActionSelectAll = 9,
	NSTextFinderActionSelectAllInSelection = 10,
	NSTextFinderActionHideFindInterface = 11,
	NSTextFinderActionShowReplaceInterface = 12,
	NSTextFinderActionHideReplaceInterface = 13
};
typedef NSInteger NSTextFinderAction;

/* The keys of the search options on NSPasteboardTypeTextFinderOptions. */
APPKIT_EXTERN NSString *const NSTextFinderCaseInsensitiveKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSTextFinderMatchingTypeKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* The values of NSTextFinderMatchingTypeKey. */
enum {
	NSTextFinderMatchingTypeContains = 0,
	NSTextFinderMatchingTypeStartsWith = 1,
	NSTextFinderMatchingTypeFullWord = 2,
	NSTextFinderMatchingTypeEndsWith = 3
};
typedef NSInteger NSTextFinderMatchingType;

/* The controller of the find bar of a client. */
@interface NSTextFinder : NSObject <NSCoding> {
@private
	void *_retro_NSTextFinder_reserved[8];
}
/* Make a text finder. */
- (id)init;
/* Get and set the client: the content to search. */
- (id <NSTextFinderClient>)client;
- (void)setClient:(id <NSTextFinderClient>)client;
/* Do ACTION. */
- (void)performAction:(NSTextFinderAction)op;
/* Return YES when ACTION is possible now. */
- (BOOL)validateAction:(NSTextFinderAction)op;
/* Get and set the view that shows the find bar. */
- (id <NSTextFinderBarContainer>)findBarContainer;
- (void)setFindBarContainer:(id <NSTextFinderBarContainer>)findBarContainer;
/* Remove the find indicator. */
- (void)cancelFindIndicator;
/* Get and set whether the find indicator follows the scrolling. */
- (BOOL)findIndicatorNeedsUpdate;
- (void)setFindIndicatorNeedsUpdate:(BOOL)flag;
/* Get and set whether the search is incremental. */
- (BOOL)isIncrementalSearchingEnabled;
- (void)setIncrementalSearchingEnabled:(BOOL)flag;
/* Get and set whether the content outside the matches becomes dark. */
- (BOOL)incrementalSearchingShouldDimContentView;
- (void)setIncrementalSearchingShouldDimContentView:(BOOL)flag;
/* Return the ranges of the incremental matches. */
- (NSArray *)incrementalMatchRanges;
/* Draw the highlight of an incremental match in RECT. */
+ (void)drawIncrementalMatchHighlightInRect:(NSRect)rect;
/* Tell the finder that the text changed. */
- (void)noteClientStringWillChange;
@end

/* The content that a text finder searches. */
@protocol NSTextFinderClient <NSObject>
@optional
/* Return YES when the client is selectable, editable and permits
   replace all. */
- (BOOL)isSelectable;
- (BOOL)allowsMultipleSelection;
- (BOOL)isEditable;
/* Return the string of the content. */
- (NSString *)string;
/* Return the substring at CHARACTERINDEX and its range. */
- (NSString *)stringAtIndex:(NSUInteger)characterIndex effectiveRange:(NSRangePointer)outRange endsWithSearchBoundary:(BOOL *)outFlag;
/* Return the length of the content. */
- (NSUInteger)stringLength;
/* Get and set the first selected range and all the selected ranges. */
- (NSRange)firstSelectedRange;
- (NSArray *)selectedRanges;
- (void)setSelectedRanges:(NSArray *)ranges;
/* Scroll the content so that RANGE is visible. */
- (void)scrollRangeToVisible:(NSRange)range;
/* Return YES when the client permits the replacement of the characters
   in RANGE with STRING. */
- (BOOL)shouldReplaceCharactersInRanges:(NSArray *)ranges withStrings:(NSArray *)strings;
/* Replace the characters in RANGE with STRING. */
- (void)replaceCharactersInRange:(NSRange)range withString:(NSString *)string;
/* Tell the client that the replacements are complete. */
- (void)didReplaceCharacters;
/* Return the view that holds the characters at INDEX and its range. */
- (NSView *)contentViewAtIndex:(NSUInteger)index effectiveCharacterRange:(NSRangePointer)outRange;
/* Return the rectangles of RANGE, in the coordinates of the content view. */
- (NSArray *)rectsForCharacterRange:(NSRange)range;
/* Return the ranges of the visible characters. */
- (NSArray *)visibleCharacterRanges;
/* Draw the characters of RANGE in VIEW, for the find indicator. */
- (void)drawCharactersInRange:(NSRange)range forContentView:(NSView *)view;
@end

/* The view that shows a find bar. */
@protocol NSTextFinderBarContainer <NSObject>
@required
/* Get and set the find bar view. */
- (NSView *)findBarView;
- (void)setFindBarView:(NSView *)findBarView;
/* Get and set whether the find bar is visible. */
- (BOOL)isFindBarVisible;
- (void)setFindBarVisible:(BOOL)findBarVisible;
/* Tell the container that the height of the find bar changed. */
- (void)findBarViewDidChangeHeight;
@optional
/* Return the view that the find bar dims during an incremental search. */
- (NSView *)contentView;
@end
#endif
