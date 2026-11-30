/*
 * ISyncConflictPropertyType.h: the protocol of the custom property types
 * that the conflict resolver shows (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/*
 * A value of a custom property type. The conflict resolver uses the
 * NSObject methods of the value (for example -description and
 * -isEqual:) when it shows and compares the values.
 */
@protocol ISyncConflictPropertyType <NSObject>
@end

#endif
