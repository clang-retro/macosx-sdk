/*
 * XGConnection.h: a connection to an Xgrid controller (Mac OS X 10.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Xgrid Foundation documentation.
 */
#import <Foundation/Foundation.h>

@class XGAuthenticator;

/* The key paths for key-value observing of a connection. */
extern NSString * const XGConnectionKeyIsOpened;
extern NSString * const XGConnectionKeyIsClosed;
extern NSString * const XGConnectionKeyState;

/* The states of a connection. */
typedef enum {
	XGConnectionStateClosed = 0,
	XGConnectionStateOpening,
	XGConnectionStateOpen,
	XGConnectionStateClosing
} XGConnectionState;

@interface XGConnection : NSObject
{
@private
	id _connectionInternal;
}
- (id)initWithHostname:(NSString *)hostname portnumber:(UInt32)portnumber;
- (id)initWithNetService:(NSNetService *)netService;
- (id)delegate;
- (void)setDelegate:(id)delegate;
- (XGAuthenticator *)authenticator;
- (void)setAuthenticator:(XGAuthenticator *)authenticator;
- (XGConnectionState)state;
- (BOOL)isOpened;
- (BOOL)isClosed;
- (NSString *)hostname;
- (UInt32)portnumber;
- (NSString *)name;
- (NSString *)servicePrincipal;
- (void)setServicePrincipal:(NSString *)servicePrincipal;
- (NSError *)error;
- (void)open;
- (void)close;
@end

/* The methods of the delegate of a connection. */
@interface NSObject (XGConnectionDelegate)
- (void)connectionDidOpen:(XGConnection *)connection;
- (void)connectionDidNotOpen:(XGConnection *)connection withError:(NSError *)error;
- (void)connectionDidClose:(XGConnection *)connection;
@end
