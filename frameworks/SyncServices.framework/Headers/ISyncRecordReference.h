/*
 * ISyncRecordReference.h: a reference to a record that stays valid when
 * the record identifier of a client changes (Mac OS X 10.5 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Sync Services documentation.
 */
#import <Foundation/Foundation.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/*
 * An opaque reference to a record. Get one from ISyncSession, keep it
 * (it supports NSCoding), and change it back to a record identifier with
 * ISyncSession or ISyncRecordSnapshot.
 */
@interface ISyncRecordReference : NSObject <NSCoding>
@end

#endif
