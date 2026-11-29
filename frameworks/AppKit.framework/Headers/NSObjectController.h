/*
 * NSObjectController.h: a bindings controller of one object (10.3 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSController.h>
#import <AppKit/NSUserInterfaceValidation.h>

@class NSArray, NSError, NSFetchRequest, NSManagedObjectContext,
	NSPredicate, NSString;

/* A controller of the content object. */
@interface NSObjectController : NSController {
@private
	void *_retro_NSObjectController_reserved[10];
}
- (id)initWithContent:(id)content;
- (void)setContent:(id)content;
- (id)content;
- (id)selection;
- (NSArray *)selectedObjects;
- (void)setAutomaticallyPreparesContent:(BOOL)flag;
- (BOOL)automaticallyPreparesContent;
- (void)prepareContent;
- (void)setObjectClass:(Class)objectClass;
- (Class)objectClass;
- (id)newObject;
- (void)addObject:(id)object;
- (void)removeObject:(id)object;
- (void)setEditable:(BOOL)flag;
- (BOOL)isEditable;
- (void)add:(id)sender;
- (BOOL)canAdd;
- (void)remove:(id)sender;
- (BOOL)canRemove;
- (BOOL)validateUserInterfaceItem:(id <NSValidatedUserInterfaceItem>)item;
- (NSManagedObjectContext *)managedObjectContext AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setManagedObjectContext:(NSManagedObjectContext *)managedObjectContext AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSString *)entityName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setEntityName:(NSString *)entityName AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSPredicate *)fetchPredicate AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setFetchPredicate:(NSPredicate *)predicate AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)fetchWithRequest:(NSFetchRequest *)fetchRequest merge:(BOOL)merge error:(NSError **)error AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)fetch:(id)sender AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setUsesLazyFetching:(BOOL)enabled AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)usesLazyFetching AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSFetchRequest *)defaultFetchRequest AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
@end
