/*
 * NSTreeController.h: a bindings controller of a tree of objects (10.4
 * and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <AppKit/NSObjectController.h>

@class NSArray, NSIndexPath, NSString, NSTreeNode;

/* A controller that sorts and selects the nodes of a tree. */
@interface NSTreeController : NSObjectController {
@private
	void *_retro_NSTreeController_reserved[12];
}
- (void)rearrangeObjects;
- (id)arrangedObjects;
- (void)setChildrenKeyPath:(NSString *)keyPath;
- (NSString *)childrenKeyPath;
- (void)setCountKeyPath:(NSString *)keyPath;
- (NSString *)countKeyPath;
- (void)setLeafKeyPath:(NSString *)keyPath;
- (NSString *)leafKeyPath;
- (void)setSortDescriptors:(NSArray *)sortDescriptors;
- (NSArray *)sortDescriptors;
- (id)content;
- (void)setContent:(id)content;
- (void)add:(id)sender;
- (void)remove:(id)sender;
- (void)addChild:(id)sender;
- (void)insert:(id)sender;
- (void)insertChild:(id)sender;
- (BOOL)canInsert;
- (BOOL)canInsertChild;
- (BOOL)canAddChild;
- (void)insertObject:(id)object atArrangedObjectIndexPath:(NSIndexPath *)indexPath;
- (void)insertObjects:(NSArray *)objects atArrangedObjectIndexPaths:(NSArray *)indexPaths;
- (void)removeObjectAtArrangedObjectIndexPath:(NSIndexPath *)indexPath;
- (void)removeObjectsAtArrangedObjectIndexPaths:(NSArray *)indexPaths;
- (void)setAvoidsEmptySelection:(BOOL)flag;
- (BOOL)avoidsEmptySelection;
- (void)setPreservesSelection:(BOOL)flag;
- (BOOL)preservesSelection;
- (void)setSelectsInsertedObjects:(BOOL)flag;
- (BOOL)selectsInsertedObjects;
- (void)setAlwaysUsesMultipleValuesMarker:(BOOL)flag;
- (BOOL)alwaysUsesMultipleValuesMarker;
- (NSArray *)selectedObjects;
- (BOOL)setSelectionIndexPaths:(NSArray *)indexPaths;
- (NSArray *)selectionIndexPaths;
- (BOOL)setSelectionIndexPath:(NSIndexPath *)indexPath;
- (NSIndexPath *)selectionIndexPath;
- (BOOL)addSelectionIndexPaths:(NSArray *)indexPaths;
- (BOOL)removeSelectionIndexPaths:(NSArray *)indexPaths;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (NSArray *)selectedNodes AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)moveNode:(NSTreeNode *)node toIndexPath:(NSIndexPath *)indexPath AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (void)moveNodes:(NSArray *)nodes toIndexPath:(NSIndexPath *)startingIndexPath AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)childrenKeyPathForNode:(NSTreeNode *)node AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)countKeyPathForNode:(NSTreeNode *)node AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (NSString *)leafKeyPathForNode:(NSTreeNode *)node AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
#endif
@end
