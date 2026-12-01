/*
 * NSPort.h: communication channels between threads and processes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#include <mach/port.h>
#include <sys/socket.h>

@class NSRunLoop, NSMutableArray, NSDate, NSConnection, NSPortMessage, NSData, NSString;

typedef int NSSocketNativeHandle;

FOUNDATION_EXPORT NSString * const NSPortDidBecomeInvalidNotification;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSPortDelegate, NSMachPortDelegate;
#endif

/* The abstract class of the ports that send and receive port messages. */
@interface NSPort : NSObject <NSCopying, NSCoding>
+ (NSPort *)port;
- (void)invalidate;
- (BOOL)isValid;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (void)setDelegate:(id <NSPortDelegate>)anObject;
- (id <NSPortDelegate>)delegate;
#else
- (void)setDelegate:(id)anObject;
- (id)delegate;
#endif
- (void)scheduleInRunLoop:(NSRunLoop *)runLoop forMode:(NSString *)mode;
- (void)removeFromRunLoop:(NSRunLoop *)runLoop forMode:(NSString *)mode;
- (NSUInteger)reservedSpaceLength;
- (BOOL)sendBeforeDate:(NSDate *)limitDate components:(NSMutableArray *)components from:(NSPort *)receivePort reserved:(NSUInteger)headerSpaceReserved;
- (BOOL)sendBeforeDate:(NSDate *)limitDate msgid:(NSUInteger)msgID components:(NSMutableArray *)components from:(NSPort *)receivePort reserved:(NSUInteger)headerSpaceReserved;
- (void)addConnection:(NSConnection *)conn toRunLoop:(NSRunLoop *)runLoop forMode:(NSString *)mode;
- (void)removeConnection:(NSConnection *)conn fromRunLoop:(NSRunLoop *)runLoop forMode:(NSString *)mode;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050 && MAC_OS_X_VERSION_MAX_ALLOWED < 1070
+ (id)allocWithZone:(NSZone *)zone;
#endif
@end

/* The method that the delegate of a port implements. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSPortDelegate <NSObject>
@optional
#else
@interface NSObject (NSPortDelegateMethods)
#endif
- (void)handlePortMessage:(NSPortMessage *)message;
@end

/* The rights that a Mach port object deallocates (10.5 and later). */
enum {
	NSMachPortDeallocateNone = 0,
	NSMachPortDeallocateSendRight = (1 << 0),
	NSMachPortDeallocateReceiveRight = (1 << 1)
};

/* A port that is a Mach port. */
@interface NSMachPort : NSPort {
@private
	id _retro_delegate;
	NSUInteger _retro_flags;
	uint32_t _retro_machPort;
	NSUInteger _retro_reserved;
}
+ (NSPort *)portWithMachPort:(uint32_t)machPort;
- (id)initWithMachPort:(uint32_t)machPort;
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
- (void)setDelegate:(id <NSMachPortDelegate>)anObject;
- (id <NSMachPortDelegate>)delegate;
#else
- (void)setDelegate:(id)anObject;
- (id)delegate;
#endif
+ (NSPort *)portWithMachPort:(uint32_t)machPort options:(NSUInteger)f AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (id)initWithMachPort:(uint32_t)machPort options:(NSUInteger)f AVAILABLE_MAC_OS_X_VERSION_10_5_AND_LATER;
- (uint32_t)machPort;
- (void)scheduleInRunLoop:(NSRunLoop *)runLoop forMode:(NSString *)mode;
- (void)removeFromRunLoop:(NSRunLoop *)runLoop forMode:(NSString *)mode;
@end

/* The method that the delegate of a Mach port can implement. */
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1060
@protocol NSMachPortDelegate <NSPortDelegate>
@optional
#else
@interface NSObject (NSMachPortDelegateMethods)
#endif
- (void)handleMachMessage:(void *)msg;
@end

/* A port for local messages, between processes of one host. */
@interface NSMessagePort : NSPort {
@private
	void *_retro_port;
	id _retro_delegate;
}
@end

/* A port that is a BSD socket. */
@interface NSSocketPort : NSPort {
@private
	void *_retro_receiver;
	id _retro_connectors;
	void *_retro_loops;
	void *_retro_data;
	id _retro_signature;
	id _retro_delegate;
	id _retro_lock;
	NSUInteger _retro_maxSize;
	NSUInteger _retro_maxSockets;
	NSUInteger _retro_reserved;
}
- (id)init;
- (id)initWithTCPPort:(unsigned short)port;
- (id)initWithProtocolFamily:(int)family socketType:(int)type protocol:(int)protocol address:(NSData *)address;
- (id)initWithProtocolFamily:(int)family socketType:(int)type protocol:(int)protocol socket:(NSSocketNativeHandle)sock;
- (id)initRemoteWithTCPPort:(unsigned short)port host:(NSString *)hostName;
- (id)initRemoteWithProtocolFamily:(int)family socketType:(int)type protocol:(int)protocol address:(NSData *)address;
- (int)protocolFamily;
- (int)socketType;
- (int)protocol;
- (NSData *)address;
- (NSSocketNativeHandle)socket;
@end
