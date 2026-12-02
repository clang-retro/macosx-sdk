/*
 * NSDraggingItem.h: one item of a dragging session and the image
 * components that show it (10.7 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
@class NSArray, NSString;

/* The keys of the standard image components. */
APPKIT_EXTERN NSString *const NSDraggingImageComponentIconKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;
APPKIT_EXTERN NSString *const NSDraggingImageComponentLabelKey AVAILABLE_MAC_OS_X_VERSION_10_7_AND_LATER;

/* One part of the image of a dragged item. */
@interface NSDraggingImageComponent : NSObject {
@private
	void *_retro_NSDraggingImageComponent_reserved[6];
}
/* Make a component with the key KEY. */
+ (id)draggingImageComponentWithKey:(NSString *)key;
- (id)initWithKey:(NSString *)key;
/* Get and set the key. */
- (NSString *)key;
- (void)setKey:(NSString *)key;
/* Get and set the contents: an NSImage or a CGImageRef. */
- (id)contents;
- (void)setContents:(id)contents;
/* Get and set the frame, in the coordinates of the dragging item. */
- (NSRect)frame;
- (void)setFrame:(NSRect)frame;
@end

/* One item of a drag. */
@interface NSDraggingItem : NSObject {
@private
	void *_retro_NSDraggingItem_reserved[6];
}
/* Make an item for PASTEBOARDWRITER, an object that obeys
   NSPasteboardWriting. */
- (id)initWithPasteboardWriter:(id)pasteboardWriter;
/* Return the object that writes the item to the pasteboard. */
- (id)item;
/* Get and set the frame of the item. */
- (NSRect)draggingFrame;
- (void)setDraggingFrame:(NSRect)draggingFrame;
#if NS_BLOCKS_AVAILABLE
/* Get and set the block that returns the image components. */
- (NSArray *(^)(void))imageComponentsProvider;
- (void)setImageComponentsProvider:(NSArray *(^)(void))provider;
#endif
/* Set the frame and one image component with the key
   NSDraggingImageComponentIconKey. */
- (void)setDraggingFrame:(NSRect)frame contents:(id)contents;
/* Return the image components. */
- (NSArray *)imageComponents;
@end
#endif
