/*
 * ISyncChange.h: a change to one record (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

/* The kinds of changes. */
typedef enum {
	ISyncChangeTypeNone = 0,
	ISyncChangeTypeAdd,
	ISyncChangeTypeModify,
	ISyncChangeTypeDelete
} ISyncChangeType;

/* The keys and values of one property change. */
extern NSString * const ISyncChangePropertyActionKey;
extern NSString * const ISyncChangePropertySet;
extern NSString * const ISyncChangePropertyClear;
extern NSString * const ISyncChangePropertyNameKey;
extern NSString * const ISyncChangePropertyValueKey;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
/* The key of a change whose value is the default value of the property (10.6 and later). */
extern NSString * const ISyncChangePropertyValueIsDefaultKey;
#endif

@interface ISyncChange : NSObject <NSCoding>
+ (id)changeWithType:(ISyncChangeType)type recordIdentifier:(NSString *)recordIdentifier changes:(NSArray *)changes;
- (id)initWithChangeType:(ISyncChangeType)type recordIdentifier:(NSString *)recordIdentifier changes:(NSArray *)changes;
- (ISyncChangeType)type;
- (NSString *)recordIdentifier;
- (NSDictionary *)record;
- (NSArray *)changes;
@end
