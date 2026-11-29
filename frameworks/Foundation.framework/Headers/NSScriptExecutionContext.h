/*
 * NSScriptExecutionContext.h: the context of the script command that
 * runs.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

@class NSConnection;

/* The top-level object and the objects under evaluation of the current
   script command. */
@interface NSScriptExecutionContext : NSObject {
@private
	id _retro_topLevelObject;
	id _retro_objectBeingTested;
	id _retro_rangeContainerObject;
	id _retro_moreVars;
}
+ (NSScriptExecutionContext *)sharedScriptExecutionContext;
- (id)topLevelObject;
- (void)setTopLevelObject:(id)obj;
- (id)objectBeingTested;
- (void)setObjectBeingTested:(id)obj;
- (id)rangeContainerObject;
- (void)setRangeContainerObject:(id)obj;
@end
