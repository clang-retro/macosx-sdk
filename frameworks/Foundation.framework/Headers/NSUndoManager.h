/*
 * NSUndoManager.h: record operations so that the user can undo and redo
 * them.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSArray, NSString;

/* The priority of the run loop observer of an undo manager. */
enum {
	NSUndoCloseGroupingRunLoopOrdering = 350000
};

/* Records operations in groups, and undoes and redoes the groups. */
@interface NSUndoManager : NSObject {
@private
	void *_retro_NSUndoManager_reserved[9];
}
- (void)beginUndoGrouping;
- (void)endUndoGrouping;
- (NSInteger)groupingLevel;
- (void)disableUndoRegistration;
- (void)enableUndoRegistration;
- (BOOL)isUndoRegistrationEnabled;
- (BOOL)groupsByEvent;
- (void)setGroupsByEvent:(BOOL)groupsByEvent;
- (void)setLevelsOfUndo:(NSUInteger)levels;
- (NSUInteger)levelsOfUndo;
- (void)setRunLoopModes:(NSArray *)runLoopModes;
- (NSArray *)runLoopModes;
- (void)undo;
- (void)redo;
- (void)undoNestedGroup;
- (BOOL)canUndo;
- (BOOL)canRedo;
- (BOOL)isUndoing;
- (BOOL)isRedoing;
- (void)removeAllActions;
- (void)removeAllActionsWithTarget:(id)target;
- (void)registerUndoWithTarget:(id)target selector:(SEL)selector object:(id)anObject;
- (id)prepareWithInvocationTarget:(id)target;
- (NSString *)undoActionName;
- (NSString *)redoActionName;
- (void)setActionName:(NSString *)actionName;
- (NSString *)undoMenuItemTitle;
- (NSString *)redoMenuItemTitle;
- (NSString *)undoMenuTitleForUndoActionName:(NSString *)actionName;
- (NSString *)redoMenuTitleForUndoActionName:(NSString *)actionName;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
- (void)setActionIsDiscardable:(BOOL)discardable;
- (BOOL)undoActionIsDiscardable;
- (BOOL)redoActionIsDiscardable;
#endif
@end

FOUNDATION_EXPORT NSString * const NSUndoManagerCheckpointNotification;
FOUNDATION_EXPORT NSString * const NSUndoManagerWillUndoChangeNotification;
FOUNDATION_EXPORT NSString * const NSUndoManagerWillRedoChangeNotification;
FOUNDATION_EXPORT NSString * const NSUndoManagerDidUndoChangeNotification;
FOUNDATION_EXPORT NSString * const NSUndoManagerDidRedoChangeNotification;
FOUNDATION_EXPORT NSString * const NSUndoManagerDidOpenUndoGroupNotification;
FOUNDATION_EXPORT NSString * const NSUndoManagerWillCloseUndoGroupNotification;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1070
FOUNDATION_EXPORT NSString * const NSUndoManagerDidCloseUndoGroupNotification;

/* The key of the user info of NSUndoManagerDidCloseUndoGroupNotification:
 * an NSNumber that tells if the group is discardable. */
FOUNDATION_EXPORT NSString * const NSUndoManagerGroupIsDiscardableKey;
#endif
