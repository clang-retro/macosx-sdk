/*
 * IMServicePlugInProtocols.h: the protocols of a service plug-in and of the application that loads it.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IMServicePlugIn documentation.
 */
#import <IMServicePlugIn/IMServicePlugInTypes.h>

@protocol IMServiceApplication;

/* The methods that every service plug-in has. */
@protocol IMServicePlugIn <NSObject>
/* Make the plug-in, with the application that it reports to. */
- (id)initWithServiceApplication:(id <IMServiceApplication>)serviceApplication;
/* Change the account settings. */
- (oneway void)updateAccountSettings:(NSDictionary *)accountSettings;
/* Log in to the service. */
- (oneway void)login;
/* Log out of the service. */
- (oneway void)logout;
@end

/* The methods that the application gives to every service plug-in. */
@protocol IMServiceApplication <NSObject>
/* The plug-in has logged in. */
- (oneway void)plugInDidLogIn;
/* The plug-in has logged out (because of an error, or not). */
- (oneway void)plugInDidLogOutWithError:(NSError *)error reconnect:(BOOL)reconnect;
/* The service did not accept the login. */
- (oneway void)plugInDidFailToAuthenticate;
/* The properties of a handle have changed. */
- (oneway void)plugInDidUpdateProperties:(NSDictionary *)changes ofHandle:(NSString *)handle;
@end
