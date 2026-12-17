/*
 * PHObject.h: the base class of the objects of the library.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Photos documentation.
 */
#import <Photos/PhotosTypes.h>

@interface PHObject : NSObject <NSCopying>
@property (nonatomic, copy, readonly) NSString *localIdentifier;
@end

/* An object that a change request will make. */
@interface PHObjectPlaceholder : PHObject
@end
