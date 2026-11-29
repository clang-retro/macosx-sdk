/*
 * NSRulerMarker.h: the markers of a ruler view.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/AppKitDefines.h>

@class NSEvent, NSImage, NSRulerView;

/* A marker of a ruler: an image at a location. */
@interface NSRulerMarker : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSRulerMarker_reserved[7];
}
- (id)initWithRulerView:(NSRulerView *)ruler markerLocation:(float)location image:(NSImage *)image imageOrigin:(NSPoint)imageOrigin;
- (NSRulerView *)ruler;
- (void)setMarkerLocation:(float)location;
- (float)markerLocation;
- (void)setImage:(NSImage *)image;
- (NSImage *)image;
- (void)setImageOrigin:(NSPoint)imageOrigin;
- (NSPoint)imageOrigin;
- (void)setMovable:(BOOL)flag;
- (void)setRemovable:(BOOL)flag;
- (BOOL)isMovable;
- (BOOL)isRemovable;
- (BOOL)isDragging;
- (void)setRepresentedObject:(id <NSCopying>)representedObject;
- (id <NSCopying>)representedObject;
- (NSRect)imageRectInRuler;
- (float)thicknessRequiredInRuler;
- (void)drawRect:(NSRect)rect;
- (BOOL)trackMouse:(NSEvent *)mouseDownEvent adding:(BOOL)isAdding;
@end
