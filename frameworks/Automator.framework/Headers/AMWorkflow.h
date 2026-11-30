/*
 * AMWorkflow.h: a workflow: a list of actions that run in order (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Automator documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
@class AMAction;

@interface AMWorkflow : NSObject <NSCopying>
{
@private
	id _signpost;
	id _reserved;
	void *_retro_AMWorkflow_reserved[18];
}
+ (id)runWorkflowAtURL:(NSURL *)fileURL withInput:(id)input error:(NSError **)error;
- (id)initWithContentsOfURL:(NSURL *)fileURL error:(NSError **)outError;
- (BOOL)writeToURL:(NSURL *)fileURL error:(NSError **)outError;
- (BOOL)setValue:(id)value forVariableWithName:(NSString *)variableName;
- (id)valueForVariableWithName:(NSString *)variableName;
- (void)addAction:(AMAction *)action;
- (void)removeAction:(AMAction *)action;
- (void)insertAction:(AMAction *)action atIndex:(NSUInteger)index;
- (void)moveActionAtIndex:(NSUInteger)startIndex toIndex:(NSUInteger)endIndex;
- (NSURL *)fileURL;
- (NSArray *)actions;
- (id)input;
- (void)setInput:(id)input;
@end
#endif
