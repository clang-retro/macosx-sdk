/*
 * SFAuthorization.h: an Objective-C wrapper of an authorization
 * reference (Mac OS X 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SecurityFoundation documentation
 * (SFAuthorization Class Reference).
 */
#import <Foundation/Foundation.h>
#include <AvailabilityMacros.h>
#include <Security/Authorization.h>

/*
 * An authorization. The instance variables give the instance size of
 * the class on Mac OS X 10.4 and 10.5 (measured).
 */
@interface SFAuthorization : NSObject <NSCoding> {
@private
	AuthorizationRef _authorization;
	id _reserved;
}
+ (id)authorization;
+ (id)authorizationWithFlags:(AuthorizationFlags)flags
	rights:(const AuthorizationRights *)rights
	environment:(const AuthorizationEnvironment *)environment;
- (id)initWithFlags:(AuthorizationFlags)flags
	rights:(const AuthorizationRights *)rights
	environment:(const AuthorizationEnvironment *)environment;
- (AuthorizationRef)authorizationRef;
- (void)invalidateCredentials;
- (OSStatus)permitWithRights:(const AuthorizationRights *)rights
	flags:(AuthorizationFlags)flags
	environment:(const AuthorizationEnvironment *)environment
	authorizedRights:(AuthorizationRights *)authorizedRights;
- (OSStatus)permitWithRight:(AuthorizationString)rightName flags:(AuthorizationFlags)flags;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (BOOL)obtainWithRights:(const AuthorizationRights *)rights
	flags:(AuthorizationFlags)flags
	environment:(const AuthorizationEnvironment *)environment
	authorizedRights:(AuthorizationRights **)authorizedRights
	error:(NSError **)error;
- (BOOL)obtainWithRight:(AuthorizationString)rightName flags:(AuthorizationFlags)flags
	error:(NSError **)error;
#endif
@end
