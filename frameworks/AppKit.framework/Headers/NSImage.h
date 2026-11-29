/*
 * NSImage.h: images, which hold one or more image representations.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception). Written from the public
 * Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <AppKit/NSGraphics.h>

@class NSArray, NSColor, NSData, NSImageRep, NSString;

/* An image. */
@interface NSImage : NSObject <NSCopying, NSCoding> {
@private
	void *_retro_NSImage_reserved[6];
}
+ (id)imageNamed:(NSString *)name;
- (id)initWithSize:(NSSize)aSize;
- (id)initWithData:(NSData *)data;
- (id)initWithContentsOfFile:(NSString *)fileName;
- (id)initByReferencingFile:(NSString *)fileName;
- (void)setSize:(NSSize)aSize;
- (NSSize)size;
- (BOOL)setName:(NSString *)string;
- (NSString *)name;
- (void)setFlipped:(BOOL)flag;
- (BOOL)isFlipped;
- (void)setBackgroundColor:(NSColor *)aColor;
- (NSColor *)backgroundColor;
- (void)compositeToPoint:(NSPoint)aPoint operation:(NSCompositingOperation)op;
- (void)compositeToPoint:(NSPoint)aPoint fromRect:(NSRect)aRect operation:(NSCompositingOperation)op;
- (void)compositeToPoint:(NSPoint)aPoint operation:(NSCompositingOperation)op fraction:(float)delta;
- (void)drawAtPoint:(NSPoint)point fromRect:(NSRect)fromRect operation:(NSCompositingOperation)op
	   fraction:(float)delta;
- (void)drawInRect:(NSRect)rect fromRect:(NSRect)fromRect operation:(NSCompositingOperation)op
	  fraction:(float)delta;
- (void)addRepresentation:(NSImageRep *)imageRep;
- (void)addRepresentations:(NSArray *)imageReps;
- (void)removeRepresentation:(NSImageRep *)imageRep;
- (NSArray *)representations;
- (void)lockFocus;
- (void)unlockFocus;
- (NSData *)TIFFRepresentation;
- (BOOL)isValid;
@end
