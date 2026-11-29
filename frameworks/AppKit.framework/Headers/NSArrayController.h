/*
 * NSArrayController.h: a bindings controller of an array of objects
 * (10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSObjectController.h>

@class NSArray, NSIndexSet, NSMutableArray, NSPredicate;

/* A controller that sorts, filters and selects the objects of an
   array. */
@interface NSArrayController : NSObjectController {
@private
	void *_retro_NSArrayController_reserved[12];
}
- (void)rearrangeObjects;
- (void)setAutomaticallyRearrangesObjects:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (BOOL)automaticallyRearrangesObjects AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSArray *)automaticRearrangementKeyPaths AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)didChangeArrangementCriteria AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)setSortDescriptors:(NSArray *)sortDescriptors;
- (NSArray *)sortDescriptors;
- (void)setFilterPredicate:(NSPredicate *)filterPredicate AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSPredicate *)filterPredicate AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (void)setClearsFilterPredicateOnInsertion:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)clearsFilterPredicateOnInsertion AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (NSArray *)arrangeObjects:(NSArray *)objects;
- (id)arrangedObjects;
- (void)setAvoidsEmptySelection:(BOOL)flag;
- (BOOL)avoidsEmptySelection;
- (void)setPreservesSelection:(BOOL)flag;
- (BOOL)preservesSelection;
- (void)setSelectsInsertedObjects:(BOOL)flag;
- (BOOL)selectsInsertedObjects;
- (void)setAlwaysUsesMultipleValuesMarker:(BOOL)flag AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)alwaysUsesMultipleValuesMarker AVAILABLE_MAC_OS_X_VERSION_10_4_AND_LATER;
- (BOOL)setSelectionIndexes:(NSIndexSet *)indexes;
- (NSIndexSet *)selectionIndexes;
- (BOOL)setSelectionIndex:(unsigned int)index;
- (unsigned int)selectionIndex;
- (BOOL)addSelectionIndexes:(NSIndexSet *)indexes;
- (BOOL)removeSelectionIndexes:(NSIndexSet *)indexes;
- (BOOL)setSelectedObjects:(NSArray *)objects;
- (NSArray *)selectedObjects;
- (BOOL)addSelectedObjects:(NSArray *)objects;
- (BOOL)removeSelectedObjects:(NSArray *)objects;
- (void)add:(id)sender;
- (void)remove:(id)sender;
- (void)insert:(id)sender;
- (BOOL)canInsert;
- (void)selectNext:(id)sender;
- (void)selectPrevious:(id)sender;
- (BOOL)canSelectNext;
- (BOOL)canSelectPrevious;
- (void)addObject:(id)object;
- (void)addObjects:(NSArray *)objects;
- (void)insertObject:(id)object atArrangedObjectIndex:(unsigned int)index;
- (void)insertObjects:(NSArray *)objects atArrangedObjectIndexes:(NSIndexSet *)indexes;
- (void)removeObjectAtArrangedObjectIndex:(unsigned int)index;
- (void)removeObjectsAtArrangedObjectIndexes:(NSIndexSet *)indexes;
- (void)removeObject:(id)object;
- (void)removeObjects:(NSArray *)objects;
@end
