/*
 * NSNull.h: the single object that stands for "no value" in a
 * collection.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 */
#import <Foundation/NSObject.h>

/* The class of the one null object. */
@interface NSNull : NSObject <NSCopying, NSCoding>
+ (NSNull *)null;
@end
