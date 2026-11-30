/*
 * SBElementArray.h: the elements of one class of a scriptable object
 * (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Scripting Bridge documentation.
 */
#import <Foundation/Foundation.h>
#import <ScriptingBridge/SBObject.h>

@interface SBElementArray : NSMutableArray
{
@private
	SBObject *_parent;
	DescType _elementCode;
	void *_reserved;
}
- (id)objectWithName:(NSString *)name;
- (id)objectWithID:(id)identifier;
- (id)objectAtLocation:(id)location;
- (NSArray *)arrayByApplyingSelector:(SEL)selector;
- (NSArray *)arrayByApplyingSelector:(SEL)aSelector withObject:(id)argument;
/* Get the values of the elements from the application. */
- (NSArray *)get;
@end
