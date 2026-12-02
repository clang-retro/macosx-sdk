/*
 * NSDragging.h: the protocols of drag and drop.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSImage, NSPasteboard, NSWindow, NSArray;

/* What a drag can do with its data. */
typedef unsigned int NSDragOperation;
enum {
	NSDragOperationNone = 0,
	NSDragOperationCopy = 1,
	NSDragOperationLink = 2,
	NSDragOperationGeneric = 4,
	NSDragOperationPrivate = 8,
	NSDragOperationAll_Obsolete = 15,
	NSDragOperationMove = 16,
	NSDragOperationDelete = 32,
	NSDragOperationEvery = 0xffffffffU
};

/* The drag that is over a destination. */
@protocol NSDraggingInfo
- (NSWindow *)draggingDestinationWindow;
- (NSDragOperation)draggingSourceOperationMask;
- (NSPoint)draggingLocation;
- (NSPoint)draggedImageLocation;
- (NSImage *)draggedImage;
- (NSPasteboard *)draggingPasteboard;
- (id)draggingSource;
- (int)draggingSequenceNumber;
- (void)slideDraggedImageTo:(NSPoint)screenPoint;
@end

/* The messages that a destination of drags gets. */
@interface NSObject (NSDraggingDestination)
- (NSDragOperation)draggingEntered:(id <NSDraggingInfo>)sender;
- (NSDragOperation)draggingUpdated:(id <NSDraggingInfo>)sender;
- (void)draggingExited:(id <NSDraggingInfo>)sender;
- (BOOL)prepareForDragOperation:(id <NSDraggingInfo>)sender;
- (BOOL)performDragOperation:(id <NSDraggingInfo>)sender;
- (void)concludeDragOperation:(id <NSDraggingInfo>)sender;
@end

/* The messages that the source of a drag gets. */
@interface NSObject (NSDraggingSource)
- (NSDragOperation)draggingSourceOperationMaskForLocal:(BOOL)flag;
- (void)draggedImage:(NSImage *)image beganAt:(NSPoint)screenPoint;
- (void)draggedImage:(NSImage *)image endedAt:(NSPoint)screenPoint operation:(NSDragOperation)operation;
- (void)draggedImage:(NSImage *)image movedTo:(NSPoint)screenPoint;
- (BOOL)ignoreModifierKeysWhileDragging;
@end

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSDraggingSession;

/* How the dragged items group under the pointer (10.7). */
enum {
	NSDraggingFormationDefault = 0,
	NSDraggingFormationNone,
	NSDraggingFormationPile,
	NSDraggingFormationList,
	NSDraggingFormationStack
};
typedef NSInteger NSDraggingFormation;

/* Where a drag goes: out of the application or in it (10.7). */
enum {
	NSDraggingContextOutsideApplication = 0,
	NSDraggingContextWithinApplication
};
typedef NSInteger NSDraggingContext;

/* The source of a dragging session (10.7). */
@protocol NSDraggingSource <NSObject>
@required
/* Return the operations that the source permits in CONTEXT. */
- (NSDragOperation)draggingSession:(NSDraggingSession *)session sourceOperationMaskForDraggingContext:(NSDraggingContext)context;
@optional
/* Tell the source that SESSION started at SCREENPOINT. */
- (void)draggingSession:(NSDraggingSession *)session willBeginAtPoint:(NSPoint)screenPoint;
/* Tell the source that SESSION moved to SCREENPOINT. */
- (void)draggingSession:(NSDraggingSession *)session movedToPoint:(NSPoint)screenPoint;
/* Tell the source that SESSION ended at SCREENPOINT with OPERATION. */
- (void)draggingSession:(NSDraggingSession *)session endedAtPoint:(NSPoint)screenPoint operation:(NSDragOperation)operation;
/* Return YES to ignore the modifier keys during SESSION. */
- (BOOL)ignoreModifierKeysForDraggingSession:(NSDraggingSession *)session;
@end
#endif
