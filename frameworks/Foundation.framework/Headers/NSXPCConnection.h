/*
 * NSXPCConnection.h: connections between processes that send messages
 * to remote objects (10.8 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>

#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1080

#include <dispatch/dispatch.h>
#include <bsm/audit.h>

@class NSMutableDictionary, NSString, NSOperationQueue, NSSet, NSLock, NSError;
@class NSXPCConnection, NSXPCListener, NSXPCInterface, NSXPCListenerEndpoint;
@protocol NSXPCListenerDelegate;

/* An object that sends messages to a remote object. */
@protocol NSXPCProxyCreating
/* Return a proxy for the remote object. */
- (id)remoteObjectProxy;
/* Return a proxy that calls HANDLER when an error occurs. */
- (id)remoteObjectProxyWithErrorHandler:(void (^)(NSError *error))handler;
@end

/* The options of a connection to a Mach service. */
enum {
	NSXPCConnectionPrivileged = (1 << 12UL)
};
typedef NSUInteger NSXPCConnectionOptions;

/* A connection to another process. */
@interface NSXPCConnection : NSObject <NSXPCProxyCreating> {
@private
	void *_retro_NSXPCConnection_reserved[16];
}

/* Initialize with a connection to the XPC service SERVICENAME. */
- (id)initWithServiceName:(NSString *)serviceName;
@property(readonly) NSString *serviceName;
/* Initialize with a connection to the Mach service NAME. */
- (id)initWithMachServiceName:(NSString *)name options:(NSXPCConnectionOptions)options;
/* Initialize with a connection to the listener of ENDPOINT. */
- (id)initWithListenerEndpoint:(NSXPCListenerEndpoint *)endpoint;

@property(readonly) NSXPCListenerEndpoint *endpoint;
@property(retain) NSXPCInterface *exportedInterface;
@property(retain) id exportedObject;
@property(retain) NSXPCInterface *remoteObjectInterface;
@property(readonly, retain) id remoteObjectProxy;
- (id)remoteObjectProxyWithErrorHandler:(void (^)(NSError *error))handler;
@property(copy) void (^interruptionHandler)(void);
@property(copy) void (^invalidationHandler)(void);

/* Start or continue the connection. */
- (void)resume;
/* Stop the connection for some time. */
- (void)suspend;
/* Stop the connection for all time. */
- (void)invalidate;

@property(readonly) au_asid_t auditSessionIdentifier;
@property(readonly) pid_t processIdentifier;
@property(readonly) uid_t effectiveUserIdentifier;
@property(readonly) gid_t effectiveGroupIdentifier;

@end

/* An object that accepts the connections of other processes. */
@interface NSXPCListener : NSObject {
@private
	void *_retro_NSXPCListener_reserved[8];
}

/* Return the listener of the XPC service of the process. */
+ (NSXPCListener *)serviceListener;
/* Return a listener that has no name. */
+ (NSXPCListener *)anonymousListener;
/* Initialize with the Mach service NAME. */
- (id)initWithMachServiceName:(NSString *)name;

@property(assign) id <NSXPCListenerDelegate> delegate;
@property(readonly) NSXPCListenerEndpoint *endpoint;

- (void)resume;
- (void)suspend;
- (void)invalidate;

@end

/* The delegate of a listener. */
@protocol NSXPCListenerDelegate <NSObject>
@optional
/* Return YES to accept NEWCONNECTION. */
- (BOOL)listener:(NSXPCListener *)listener shouldAcceptNewConnection:(NSXPCConnection *)newConnection;
@end

/* The protocol of an object that a connection exports or uses. */
@interface NSXPCInterface : NSObject {
@private
	void *_retro_NSXPCInterface_reserved[6];
}

/* Return an interface for PROTOCOL. */
+ (NSXPCInterface *)interfaceWithProtocol:(Protocol *)protocol;

@property(assign) Protocol *protocol;

/* The classes that the argument ARG of SEL can have. */
- (void)setClasses:(NSSet *)classes forSelector:(SEL)sel argumentIndex:(NSUInteger)arg ofReply:(BOOL)ofReply;
- (NSSet *)classesForSelector:(SEL)sel argumentIndex:(NSUInteger)arg ofReply:(BOOL)ofReply;
/* Send the argument ARG of SEL as a proxy with interface IFC. */
- (void)setInterface:(NSXPCInterface *)ifc forSelector:(SEL)sel argumentIndex:(NSUInteger)arg ofReply:(BOOL)ofReply;
- (NSXPCInterface *)interfaceForSelector:(SEL)sel argumentIndex:(NSUInteger)arg ofReply:(BOOL)ofReply;

@end

/* A reference to a listener that a process can send to another process. */
@interface NSXPCListenerEndpoint : NSObject <NSSecureCoding> {
@private
	void *_retro_NSXPCListenerEndpoint_reserved;
}
@end

#endif
