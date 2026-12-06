/*
 * EKParticipant.h: a participant of an event.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published EventKit documentation.
 */
#import <EventKit/EKObject.h>
#import <EventKit/EKTypes.h>

@class ABAddressBook, ABPerson;

/* A participant of an event. */
EVENTKIT_CLASS_AVAILABLE(10_8, 4_0)
@interface EKParticipant : EKObject <NSCopying>

@property(readonly) NSURL *URL;
@property(readonly) NSString *name;
@property(readonly) EKParticipantStatus participantStatus;
@property(readonly) EKParticipantRole participantRole;
@property(readonly) EKParticipantType participantType;
@property(readonly, getter=isCurrentUser) BOOL currentUser;

/* Return the person in ADDRESSBOOK of the participant, or nil. */
- (ABPerson *)ABPersonInAddressBook:(ABAddressBook *)addressBook;

@end
