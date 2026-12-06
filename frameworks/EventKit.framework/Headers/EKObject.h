/*
 * EKObject.h: the base class of the EventKit objects.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EventKitDefines.h>

/* The base class of the objects of an event store. */
EVENTKIT_CLASS_AVAILABLE(10_8, 4_0)
@interface EKObject : NSObject

/* Return YES when the object has changes that are not saved. */
- (BOOL)hasChanges;
/* Return YES when the object is not saved yet. */
- (BOOL)isNew;
/* Discard the changes that are not saved. */
- (void)reset;
/* Discard the changes and read the object again. */
- (void)rollback;
/* Read the object again; return NO when it is gone. */
- (BOOL)refresh;

@end
