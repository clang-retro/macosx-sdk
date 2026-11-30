/*
 * SFAuthorizationPluginView.h: the view of an authorization plug-in in
 * the login window and in authorization dialogs (Mac OS X 10.5 and
 * later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published SecurityInterface documentation
 * (SFAuthorizationPluginView Class Reference).
 */
#import <Cocoa/Cocoa.h>
#include <AvailabilityMacros.h>
#include <Security/AuthorizationPlugin.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050

/* The buttons of the authorization dialog. */
typedef enum {
	SFButtonTypeCancel = NSCancelButton,
	SFButtonTypeOK = NSOKButton,
	SFButtonTypeBack = SFButtonTypeCancel,
	SFButtonTypeLogin = SFButtonTypeOK
} SFButtonType;

/* The views that a plug-in can give. */
typedef enum {
	SFViewTypeIdentityAndCredentials,
	SFViewTypeCredentials
} SFViewType;

/* The keys of the user information of willActivateWithUser:. */
extern NSString * const SFAuthorizationPluginViewUserNameKey;
extern NSString * const SFAuthorizationPluginViewUserShortNameKey;

/* The name of the exception that displayView raises when it fails. */
extern NSString * const SFDisplayViewException;

/*
 * The instance size of this class is not known: do not make subclasses
 * with instance variables. A plug-in makes a subclass without instance
 * variables and keeps its state in other objects.
 */
@interface SFAuthorizationPluginView : NSObject {
@private
	void *_retro_SFAuthorizationPluginView_reserved[16];
}
- (id)initWithCallbacks:(const AuthorizationCallbacks *)callbacks
	andEngineRef:(AuthorizationEngineRef)engineRef;
- (AuthorizationEngineRef)engineRef;
- (const AuthorizationCallbacks *)callbacks;
- (void)buttonPressed:(SFButtonType)inButtonType;
- (OSStatus)lastError;
- (void)didActivate;
- (void)willActivateWithUser:(NSDictionary *)inUserInformation;
- (void)didDeactivate;
- (NSView *)firstKeyView;
- (NSResponder *)firstResponder;
- (NSView *)lastKeyView;
- (void)setEnabled:(BOOL)inEnabled;
- (NSView *)viewForType:(SFViewType)inType;
- (void)displayView;
- (void)setButton:(SFButtonType)inButtonType enabled:(BOOL)inEnabled;
- (void)updateView;
@end

#endif /* MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 */
