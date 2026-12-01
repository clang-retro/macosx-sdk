/*
 * IMServicePlugInChatRoomSupport.h: the chat room support of a service plug-in.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published IMServicePlugIn documentation.
 */
#import <IMServicePlugIn/IMServicePlugInProtocols.h>

@class IMServicePlugInMessage;

/* The methods of a plug-in that has chat rooms. */
@protocol IMServicePlugInChatRoomSupport
/* Join a chat room. */
- (oneway void)joinChatRoom:(NSString *)roomName;
/* Leave a chat room. */
- (oneway void)leaveChatRoom:(NSString *)roomName;
/* Invite handles to a chat room. */
- (oneway void)inviteHandles:(NSArray *)handles
                  toChatRoom:(NSString *)roomName
                 withMessage:(IMServicePlugInMessage *)message;
/* Send a message to a chat room. */
- (oneway void)sendMessage:(IMServicePlugInMessage *)message toChatRoom:(NSString *)roomName;
/* Decline an invitation to a chat room. */
- (oneway void)declineChatRoomInvitation:(NSString *)roomName;
@end

/* The methods that the application gives to a plug-in that has chat rooms. */
@protocol IMServiceApplicationChatRoomSupport <IMServiceApplication>
/* An invitation to a chat room has arrived. */
- (oneway void)plugInDidReceiveInvitation:(IMServicePlugInMessage *)invitation
                              forChatRoom:(NSString *)roomName
                               fromHandle:(NSString *)handle;
/* A message in a chat room has arrived. */
- (oneway void)plugInDidReceiveMessage:(IMServicePlugInMessage *)message
                           forChatRoom:(NSString *)roomName
                            fromHandle:(NSString *)handle;
/* A notice in a chat room has arrived. */
- (oneway void)plugInDidReceiveNotice:(NSString *)notice forChatRoom:(NSString *)roomName;
/* A message to a chat room was sent, or it failed. */
- (oneway void)plugInDidSendMessage:(IMServicePlugInMessage *)message
                         toChatRoom:(NSString *)roomName
                              error:(NSError *)error;
/* The user has joined a chat room. */
- (oneway void)plugInDidJoinChatRoom:(NSString *)roomName;
/* The user has left a chat room. */
- (oneway void)plugInDidLeaveChatRoom:(NSString *)roomName error:(NSError *)error;
/* Handles have joined a chat room. */
- (oneway void)handles:(NSArray *)handles didJoinChatRoom:(NSString *)roomName;
/* Handles have left a chat room. */
- (oneway void)handles:(NSArray *)handles didLeaveChatRoom:(NSString *)roomName;
@end
