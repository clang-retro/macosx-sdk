/*
 * NSUUID.h: universally unique identifiers (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

#include <uuid/uuid.h>

@class NSString;

/* A universally unique identifier (RFC 4122 version 4). */
@interface NSUUID : NSObject <NSCopying, NSSecureCoding>

/* Make a new random identifier. */
+ (id)UUID;
/* Initialize with a new random identifier. */
- (id)init;
/* Initialize from a string such as "E621E1F8-C36C-495A-93FC-0C247A3E6E5F".
   Return nil when the string is not correct. */
- (id)initWithUUIDString:(NSString *)string;
/* Initialize from 16 bytes. */
- (id)initWithUUIDBytes:(const uuid_t)bytes;
/* Copy the 16 bytes into UUID. */
- (void)getUUIDBytes:(uuid_t)uuid;
/* The identifier as a string of upper-case hexadecimal digits. */
@property(readonly, copy) NSString *UUIDString;

@end

#endif
