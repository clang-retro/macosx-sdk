/*
 * CKShare.h: a record that shares a hierarchy of records with other
 * users (10.12).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKRecord.h>

@class CKUserIdentity, NSPersonNameComponents;

/* The keys of the title, the thumbnail and the type of a share. */
CK_EXTERN NSString * const CKShareTitleKey;
CK_EXTERN NSString * const CKShareThumbnailImageDataKey;
CK_EXTERN NSString * const CKShareTypeKey;

/* The permission of a participant or of the public. */
enum {
	CKShareParticipantPermissionUnknown = 0,
	CKShareParticipantPermissionNone = 1,
	CKShareParticipantPermissionReadOnly = 2,
	CKShareParticipantPermissionReadWrite = 3
};
typedef NSInteger CKShareParticipantPermission;

/* The state of the acceptance of a participant. */
enum {
	CKShareParticipantAcceptanceStatusUnknown = 0,
	CKShareParticipantAcceptanceStatusPending = 1,
	CKShareParticipantAcceptanceStatusAccepted = 2,
	CKShareParticipantAcceptanceStatusRemoved = 3
};
typedef NSInteger CKShareParticipantAcceptanceStatus;

/* A user who has access to a share. */
@interface CKShareParticipant : NSObject <NSSecureCoding, NSCopying>
@property (nonatomic, readonly, strong) CKUserIdentity *userIdentity;
@property (nonatomic, readonly, assign) CKShareParticipantAcceptanceStatus acceptanceStatus;
@property (nonatomic, assign) CKShareParticipantPermission permission;
@end

@interface CKShare : CKRecord <NSSecureCoding, NSCopying>
- (instancetype)initWithRootRecord:(CKRecord *)rootRecord;
- (instancetype)initWithRootRecord:(CKRecord *)rootRecord shareID:(CKRecordID *)shareID;
@property (nonatomic, assign) CKShareParticipantPermission publicPermission;
@property (nonatomic, readonly, copy) NSURL *URL;
@property (nonatomic, readonly, copy) NSArray *participants;
@property (nonatomic, readonly, copy) CKShareParticipant *owner;
@property (nonatomic, readonly, copy) CKShareParticipant *currentUserParticipant;
- (void)addParticipant:(CKShareParticipant *)participant;
- (void)removeParticipant:(CKShareParticipant *)participant;
@end

/* The name and contact data of a user. */
@interface CKUserIdentity : NSObject <NSSecureCoding, NSCopying>
@property (nonatomic, readonly, copy) CKRecordID *userRecordID;
@property (nonatomic, readonly, copy) NSPersonNameComponents *nameComponents;
@property (nonatomic, readonly, assign) BOOL hasiCloudAccount;
@end
