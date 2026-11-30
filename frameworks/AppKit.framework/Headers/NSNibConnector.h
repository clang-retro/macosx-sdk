/*
 * NSNibConnector.h: a connection between two objects of a nib file.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>

@class NSString;

/* A connection from a source object to a destination object. */
@interface NSNibConnector : NSObject <NSCoding> {
@private
	id _source;
	id _destination;
	NSString *_label;
}
- (id)source;
- (void)setSource:(id)source;
- (id)destination;
- (void)setDestination:(id)destination;
- (NSString *)label;
- (void)setLabel:(NSString *)label;
- (void)replaceObject:(id)oldObject withObject:(id)newObject;
- (void)establishConnection;
@end
