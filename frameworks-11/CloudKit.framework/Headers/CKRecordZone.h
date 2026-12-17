/*
 * CKRecordZone.h: a zone of a database, and its identifier.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKDefines.h>

/* The names of the default zone, of the owner of a zone and of the
 * current user. */
CK_EXTERN NSString * const CKRecordZoneDefaultName;
CK_EXTERN NSString * const CKCurrentUserDefaultName;
CK_EXTERN NSString * const CKOwnerDefaultName;

@interface CKRecordZoneID : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithZoneName:(NSString *)zoneName ownerName:(NSString *)ownerName;
@property (nonatomic, readonly, strong) NSString *zoneName;
@property (nonatomic, readonly, strong) NSString *ownerName;
@end

/* The things that a zone can do. */
enum {
	CKRecordZoneCapabilityFetchChanges = 1 << 0,
	CKRecordZoneCapabilityAtomic = 1 << 1,
	CKRecordZoneCapabilitySharing = 1 << 2
};
typedef NSUInteger CKRecordZoneCapabilities;

@interface CKRecordZone : NSObject <NSSecureCoding, NSCopying>
+ (CKRecordZone *)defaultRecordZone;
- (instancetype)initWithZoneName:(NSString *)zoneName;
- (instancetype)initWithZoneID:(CKRecordZoneID *)zoneID;
@property (nonatomic, readonly, strong) CKRecordZoneID *zoneID;
@property (nonatomic, readonly, assign) CKRecordZoneCapabilities capabilities;
@end
