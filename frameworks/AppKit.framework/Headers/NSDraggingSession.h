/*
 * NSDraggingSession.h: one drag of the user, from the start to the
 * drop (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>
#import <AppKit/NSDragging.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSArray, NSDictionary, NSDraggingItem, NSPasteboard, NSView;

/* The options of the enumeration of dragging items. */
enum {
	NSDraggingItemEnumerationConcurrent = 1UL << 0,
	NSDraggingItemEnumerationClearNonenumeratedImages = 1UL << 16
};
typedef NSUInteger NSDraggingItemEnumerationOptions;

/* One drag. */
@interface NSDraggingSession : NSObject {
@private
	void *_retro_NSDraggingSession_reserved[16];
}
/* Get and set how the items group under the pointer. */
- (NSDraggingFormation)draggingFormation;
- (void)setDraggingFormation:(NSDraggingFormation)draggingFormation;
/* Get and set whether the items go back to the start when the drop fails. */
- (BOOL)animatesToStartingPositionsOnCancelOrFail;
- (void)setAnimatesToStartingPositionsOnCancelOrFail:(BOOL)flag;
/* Get and set the index of the item under the pointer. */
- (NSInteger)draggingLeaderIndex;
- (void)setDraggingLeaderIndex:(NSInteger)index;
/* Return the pasteboard of the drag. */
- (NSPasteboard *)draggingPasteboard;
/* Return the number that identifies the drag. */
- (NSInteger)draggingSequenceNumber;
/* Return the location of the pointer, in screen coordinates. */
- (NSPoint)draggingLocation;
#if NS_BLOCKS_AVAILABLE
/* Call BLOCK for each item of CLASSARRAY that VIEW can show. */
- (void)enumerateDraggingItemsWithOptions:(NSDraggingItemEnumerationOptions)enumOpts forView:(NSView *)view classes:(NSArray *)classArray searchOptions:(NSDictionary *)searchOptions usingBlock:(void (^)(NSDraggingItem *draggingItem, NSInteger idx, BOOL *stop))block;
#endif
@end
#endif
