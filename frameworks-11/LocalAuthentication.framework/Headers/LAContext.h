/*
 * LAContext.h: a context that evaluates an authentication policy.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published LocalAuthentication documentation.
 */
#import <Foundation/Foundation.h>
#import <LocalAuthentication/LAPublicDefines.h>

/* The policies that a context can evaluate. */
enum {
	LAPolicyDeviceOwnerAuthenticationWithBiometrics = 1,
	LAPolicyDeviceOwnerAuthentication = 2,
	LAPolicyDeviceOwnerAuthenticationWithWatch = 3,
	LAPolicyDeviceOwnerAuthenticationWithBiometricsOrWatch = 4
};
typedef NSInteger LAPolicy;

/* The credential types for setCredential:type:. */
enum {
	LACredentialTypeApplicationPassword = 0
};
typedef NSInteger LACredentialType;

/* The access control operations for evaluateAccessControl:. */
enum {
	LAAccessControlOperationCreateItem = 0,
	LAAccessControlOperationUseItem = 1,
	LAAccessControlOperationCreateKey = 2,
	LAAccessControlOperationUseKeySign = 3,
	LAAccessControlOperationUseKeyDecrypt = 4,
	LAAccessControlOperationUseKeyKeyExchange = 5
};
typedef NSInteger LAAccessControlOperation;

/* The kinds of biometry of the computer (10.13.2 and later). */
enum {
	LABiometryTypeNone = 0,
	LABiometryNone = 0,
	LABiometryTypeTouchID = 1,
	LABiometryTypeFaceID = 2
};
typedef NSInteger LABiometryType;

/* The longest time, in seconds, that a Touch ID match stays valid. */
LA_EXTERN const NSTimeInterval LATouchIDAuthenticationMaximumAllowableReuseDuration;

@interface LAContext : NSObject

/* Tell if the context can evaluate the policy now. */
- (BOOL)canEvaluatePolicy:(LAPolicy)policy error:(NSError **)error;

/* Evaluate the policy. The reply block runs on a private queue. */
- (void)evaluatePolicy:(LAPolicy)policy localizedReason:(NSString *)localizedReason
		reply:(void (^)(BOOL success, NSError *error))reply;

/* Make the context not valid. An evaluation in progress stops. */
- (void)invalidate;

- (BOOL)setCredential:(NSData *)credential type:(LACredentialType)type;
- (BOOL)isCredentialSet:(LACredentialType)type;

@property (nonatomic, copy) NSString *localizedFallbackTitle;
@property (nonatomic, copy) NSString *localizedCancelTitle;
@property (nonatomic) NSTimeInterval touchIDAuthenticationAllowableReuseDuration;
@property (nonatomic, readonly) NSData *evaluatedPolicyDomainState;
@property (nonatomic, readonly) LABiometryType biometryType;

@end
