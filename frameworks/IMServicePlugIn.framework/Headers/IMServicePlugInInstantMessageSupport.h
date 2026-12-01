/*
 * IMServicePlugInInstantMessageSupport.h: the instant message support of a service plug-in.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IMServicePlugIn documentation.
 */
#import <IMServicePlugIn/IMServicePlugInProtocols.h>

@class IMServicePlugInMessage;

/* The methods of a plug-in that sends instant messages. */
@protocol IMServicePlugInInstantMessagingSupport
/* The user started to type a message to a handle. */
- (oneway void)userDidStartTypingToHandle:(NSString *)handle;
/* The user stopped typing a message to a handle. */
- (oneway void)userDidStopTypingToHandle:(NSString *)handle;
/* Send a message to a handle. */
- (oneway void)sendMessage:(IMServicePlugInMessage *)message toHandle:(NSString *)handle;
@end

/* The methods that the application gives to a plug-in that sends instant messages. */
@protocol IMServiceApplicationInstantMessagingSupport
/* A handle started to type a message. */
- (oneway void)handleDidStartTyping:(NSString *)handle;
/* A handle stopped typing a message. */
- (oneway void)handleDidStopTyping:(NSString *)handle;
/* A message from a handle has arrived. */
- (oneway void)plugInDidReceiveMessage:(IMServicePlugInMessage *)message fromHandle:(NSString *)handle;
/* A message to a handle was sent, or it failed. */
- (oneway void)plugInDidSendMessage:(IMServicePlugInMessage *)message
                           toHandle:(NSString *)handle
                              error:(NSError *)error;
@end
