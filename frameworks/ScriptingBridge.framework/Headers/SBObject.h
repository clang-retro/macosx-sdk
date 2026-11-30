/*
 * SBObject.h: an object of a scriptable application (Mac OS X 10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Scripting Bridge documentation.
 */
#import <Foundation/Foundation.h>
#import <CoreServices/CoreServices.h>

@class SBElementArray;

@interface SBObject : NSObject <NSCoding>
{
@private
	id _reserved;
	void *_retro_SBObject_reserved[3];
}
- (id)init;
/* Make an object for insertion into an element array. */
- (id)initWithProperties:(NSDictionary *)properties;
- (id)initWithData:(id)data;
- (id)initWithElementCode:(DescType)code properties:(NSDictionary *)properties data:(id)data;
/* Get the value of the object from the application. */
- (id)get;
- (SBObject *)propertyWithCode:(AEKeyword)code;
- (SBObject *)propertyWithClass:(Class)cls code:(AEKeyword)code;
- (SBElementArray *)elementArrayWithCode:(DescType)code;
- (id)sendEvent:(AEEventClass)eventClass id:(AEEventID)eventID parameters:(DescType)firstParamCode, ...;
- (void)setTo:(id)value;
@end
