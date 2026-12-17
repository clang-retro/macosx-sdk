/*
 * CKServerChangeToken.h: a token that marks a point in the changes of
 * a database or a zone.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published CloudKit documentation.
 */
#import <CloudKit/CKDefines.h>

@interface CKServerChangeToken : NSObject <NSCopying, NSSecureCoding>
@end
