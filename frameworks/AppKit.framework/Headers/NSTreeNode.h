/*
 * NSTreeNode.h: a node of a tree that holds an object (10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <AppKit/AppKitDefines.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class NSArray, NSIndexPath, NSMutableArray;

/* A node: an object, a parent and child nodes. */
@interface NSTreeNode : NSObject {
@private
	void *_retro_NSTreeNode_reserved[7];
}
+ (id)treeNodeWithRepresentedObject:(id)modelObject;
- (id)initWithRepresentedObject:(id)modelObject;
- (id)representedObject;
- (NSIndexPath *)indexPath;
- (BOOL)isLeaf;
- (NSArray *)childNodes;
- (NSMutableArray *)mutableChildNodes;
- (NSTreeNode *)descendantNodeAtIndexPath:(NSIndexPath *)indexPath;
- (NSTreeNode *)parentNode;
- (void)sortWithSortDescriptors:(NSArray *)sortDescriptors recursively:(BOOL)recursively;
@end
#endif
