/*
 * EKSource.h: an account that has calendars.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EKObject.h>
#import <EventKit/EKTypes.h>

/* An account that has calendars. */
EVENTKIT_CLASS_AVAILABLE(10_8, 5_0)
@interface EKSource : EKObject

@property(readonly, nonatomic) NSString *sourceIdentifier;
@property(readonly, nonatomic) EKSourceType sourceType;
@property(readonly, nonatomic) NSString *title;
@property(readonly, nonatomic) NSSet *calendars;

/* Return the calendars of the source for ENTITYTYPE. */
- (NSSet *)calendarsForEntityType:(EKEntityType)entityType;

@end
