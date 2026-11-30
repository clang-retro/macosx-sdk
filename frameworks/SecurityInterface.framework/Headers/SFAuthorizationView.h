/*
 * SFAuthorizationView.h: the lock button that asks the user for an
 * authorization (Mac OS X 10.3 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SecurityInterface documentation
 * (SFAuthorizationView Class Reference).
 */
#import <Cocoa/Cocoa.h>
#import <SecurityFoundation/SFAuthorization.h>
#include <AvailabilityMacros.h>

/* The state of an authorization view. */
typedef enum {
	SFAuthorizationStartupState,
	SFAuthorizationViewLockedState,
	SFAuthorizationViewInProgressState,
	SFAuthorizationViewUnlockedState
} SFAuthorizationViewState;

/*
 * The instance size of this class is not known: do not make subclasses
 * with instance variables.
 */
@interface SFAuthorizationView : NSView {
@private
	void *_retro_SFAuthorizationView_reserved[16];
}
- (void)setString:(AuthorizationString)authorizationString;
- (void)setAuthorizationRights:(const AuthorizationRights *)authorizationRights;
- (AuthorizationRights *)authorizationRights;
- (SFAuthorization *)authorization;
- (BOOL)updateStatus:(id)inSender;
- (void)setAutoupdate:(BOOL)autoupdate;
- (void)setAutoupdate:(BOOL)autoupdate interval:(NSTimeInterval)interval;
- (void)setDelegate:(id)delegate;
- (SFAuthorizationViewState)authorizationState;
- (void)setEnabled:(BOOL)enabled;
- (BOOL)isEnabled;
- (void)setFlags:(AuthorizationFlags)flags;
- (BOOL)authorize:(id)inSender;
- (BOOL)deauthorize:(id)inSender;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (id)delegate;
#endif
@end

/* The methods that the delegate of an authorization view can have. */
@interface NSObject (SFAuthorizationViewDelegate)
- (void)authorizationViewDidAuthorize:(SFAuthorizationView *)view;
- (void)authorizationViewDidDeauthorize:(SFAuthorizationView *)view;
- (BOOL)authorizationViewShouldDeauthorize:(SFAuthorizationView *)view;
- (void)authorizationViewCreatedAuthorization:(SFAuthorizationView *)view;
- (void)authorizationViewReleasedAuthorization:(SFAuthorizationView *)view;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
- (void)authorizationViewDidHide:(SFAuthorizationView *)view;
#endif
@end
