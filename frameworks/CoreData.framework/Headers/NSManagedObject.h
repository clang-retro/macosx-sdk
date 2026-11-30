/*
 * NSManagedObject.h: the base class of the objects that Core Data
 * manages (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Core Data documentation.
 */
#import <Foundation/Foundation.h>

@class NSEntityDescription;
@class NSManagedObjectContext;
@class NSManagedObjectID;

@interface NSManagedObject : NSObject
{
@private
	int _cd_rc;
	unsigned int _cd_stateFlags;
	id _cd_rawData;
	id _cd_entity;
	NSManagedObjectContext *_cd_managedObjectContext;
	NSManagedObjectID *_cd_objectID;
	unsigned int _cd_extraFlags;
	id _cd_observationInfo;
	id *_cd_snapshots;
	unsigned long _cd_lltoken;
	void *_cd_reserved1;
}
- (id)initWithEntity:(NSEntityDescription *)entity insertIntoManagedObjectContext:(NSManagedObjectContext *)context;
- (NSManagedObjectContext *)managedObjectContext;
- (NSEntityDescription *)entity;
- (NSManagedObjectID *)objectID;
- (BOOL)isInserted;
- (BOOL)isUpdated;
- (BOOL)isDeleted;
- (BOOL)isFault;

/* Life cycle. */
- (void)awakeFromFetch;
- (void)awakeFromInsert;
- (void)didSave;
- (void)didTurnIntoFault;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)hasFaultForRelationshipNamed:(NSString *)key AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)willSave AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)willTurnIntoFault AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif

/* Values and change notification. */
- (id)valueForKey:(NSString *)key;
- (void)setValue:(id)value forKey:(NSString *)key;
- (id)primitiveValueForKey:(NSString *)key;
- (void)setPrimitiveValue:(id)value forKey:(NSString *)key;
- (NSDictionary *)committedValuesForKeys:(NSArray *)keys;
- (NSDictionary *)changedValues;
- (void)willAccessValueForKey:(NSString *)key;
- (void)didAccessValueForKey:(NSString *)key;
- (void)willChangeValueForKey:(NSString *)key;
- (void)didChangeValueForKey:(NSString *)key;
- (void)willChangeValueForKey:(NSString *)inKey withSetMutation:(NSKeyValueSetMutationKind)inMutationKind usingObjects:(NSSet *)inObjects;
- (void)didChangeValueForKey:(NSString *)inKey withSetMutation:(NSKeyValueSetMutationKind)inMutationKind usingObjects:(NSSet *)inObjects;
- (void *)observationInfo;
- (void)setObservationInfo:(void *)inObservationInfo;

/* Validation. */
- (BOOL)validateValue:(id *)value forKey:(NSString *)key error:(NSError **)error;
- (BOOL)validateForDelete:(NSError **)error;
- (BOOL)validateForInsert:(NSError **)error;
- (BOOL)validateForUpdate:(NSError **)error;
@end
