/*
 * NSAppleEventManager.h: the Apple event handlers of a Cocoa program.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Foundation documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSAppleEventDescriptor.h>

@class NSAppleEventDescriptor;

/* An opaque token for a suspended Apple event (10.3 and later). */
typedef const struct __NSAppleEventManagerSuspension *NSAppleEventManagerSuspensionID;

FOUNDATION_EXPORT const double NSAppleEventTimeOutDefault;
FOUNDATION_EXPORT const double NSAppleEventTimeOutNone;
FOUNDATION_EXPORT NSString *NSAppleEventManagerWillProcessFirstEventNotification;

/* The object that sends Apple events to their handler methods. */
@interface NSAppleEventManager : NSObject {
@private
	BOOL _retro_isPreparedForDispatch;
	char _retro_padding[3];
}
+ (NSAppleEventManager *)sharedAppleEventManager;
- (void)setEventHandler:(id)handler andSelector:(SEL)handleEventSelector forEventClass:(AEEventClass)eventClass andEventID:(AEEventID)eventID;
- (void)removeEventHandlerForEventClass:(AEEventClass)eventClass andEventID:(AEEventID)eventID;
- (OSErr)dispatchRawAppleEvent:(const AppleEvent *)theAppleEvent withRawReply:(AppleEvent *)theReply handlerRefCon:
#if MAC_OS_X_VERSION_MAX_ALLOWED >= 1050
	(SRefCon)handlerRefCon;
#else
	(long)handlerRefCon;
#endif
- (NSAppleEventDescriptor *)currentAppleEvent;
- (NSAppleEventDescriptor *)currentReplyAppleEvent;
- (NSAppleEventManagerSuspensionID)suspendCurrentAppleEvent AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSAppleEventDescriptor *)appleEventForSuspensionID:(NSAppleEventManagerSuspensionID)suspensionID AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (NSAppleEventDescriptor *)replyAppleEventForSuspensionID:(NSAppleEventManagerSuspensionID)suspensionID AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)setCurrentAppleEventAndReplyEventWithSuspensionID:(NSAppleEventManagerSuspensionID)suspensionID AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
- (void)resumeWithSuspensionID:(NSAppleEventManagerSuspensionID)suspensionID AVAILABLE_MAC_OS_X_VERSION_10_3_AND_LATER;
@end
