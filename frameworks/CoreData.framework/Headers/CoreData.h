/*
 * CoreData.h: the umbrella header of Core Data (Mac OS X 10.4 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/Foundation.h>
#import <CoreData/CoreDataDefines.h>
#import <CoreData/CoreDataErrors.h>
#import <CoreData/NSAttributeDescription.h>
#import <CoreData/NSEntityDescription.h>
#import <CoreData/NSFetchedPropertyDescription.h>
#import <CoreData/NSFetchRequest.h>
#import <CoreData/NSManagedObject.h>
#import <CoreData/NSManagedObjectContext.h>
#import <CoreData/NSManagedObjectID.h>
#import <CoreData/NSManagedObjectModel.h>
#import <CoreData/NSPersistentStoreCoordinator.h>
#import <CoreData/NSPropertyDescription.h>
#import <CoreData/NSRelationshipDescription.h>
#import <CoreData/NSPersistentStore.h>
#import <CoreData/NSAtomicStore.h>
#import <CoreData/NSAtomicStoreCacheNode.h>
#import <CoreData/NSEntityMapping.h>
#import <CoreData/NSEntityMigrationPolicy.h>
#import <CoreData/NSFetchRequestExpression.h>
#import <CoreData/NSMappingModel.h>
#import <CoreData/NSMigrationManager.h>
#import <CoreData/NSPropertyMapping.h>
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
#import <CoreData/NSExpressionDescription.h>
#endif
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
#import <CoreData/NSPersistentStoreRequest.h>
#import <CoreData/NSSaveChangesRequest.h>
#import <CoreData/NSIncrementalStoreNode.h>
#import <CoreData/NSIncrementalStore.h>
#import <CoreData/NSMergePolicy.h>
#endif
