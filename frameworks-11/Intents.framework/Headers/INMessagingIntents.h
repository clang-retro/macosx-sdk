/*
 * INMessagingIntents.h: the intents that send a message and start an
 * audio or video call, and their responses.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Intents documentation.
 */
#import <Intents/INIntent.h>

/* The codes of a send message response. */
enum {
	INSendMessageIntentResponseCodeUnspecified = 0,
	INSendMessageIntentResponseCodeReady = 1,
	INSendMessageIntentResponseCodeInProgress = 2,
	INSendMessageIntentResponseCodeSuccess = 3,
	INSendMessageIntentResponseCodeFailure = 4,
	INSendMessageIntentResponseCodeFailureRequiringAppLaunch = 5,
	INSendMessageIntentResponseCodeFailureMessageServiceNotAvailable = 6
};
typedef NSInteger INSendMessageIntentResponseCode;

/* An intent that sends a message. */
@interface INSendMessageIntent : INIntent
- (instancetype)initWithRecipients:(NSArray *)recipients content:(NSString *)content
		speakableGroupName:(INSpeakableString *)speakableGroupName
		conversationIdentifier:(NSString *)conversationIdentifier serviceName:(NSString *)serviceName
		sender:(INPerson *)sender;
@property (readonly, copy) NSArray *recipients;
@property (readonly, copy) NSString *content;
@property (readonly, copy) INSpeakableString *speakableGroupName;
@property (readonly, copy) NSString *conversationIdentifier;
@property (readonly, copy) NSString *serviceName;
@property (readonly, copy) INPerson *sender;
@end

/* The response to a send message intent. */
@interface INSendMessageIntentResponse : INIntentResponse
- (instancetype)initWithCode:(INSendMessageIntentResponseCode)code userActivity:(NSUserActivity *)userActivity;
@property (readonly) INSendMessageIntentResponseCode code;
@end

/* The codes of a start call response. */
enum {
	INStartCallIntentResponseCodeUnspecified = 0,
	INStartCallIntentResponseCodeReady = 1,
	INStartCallIntentResponseCodeContinueInApp = 2,
	INStartCallIntentResponseCodeFailure = 3,
	INStartCallIntentResponseCodeFailureRequiringAppLaunch = 4
};
typedef NSInteger INStartAudioCallIntentResponseCode;
typedef NSInteger INStartVideoCallIntentResponseCode;

/* An intent that starts an audio call. */
@interface INStartAudioCallIntent : INIntent
- (instancetype)initWithContacts:(NSArray *)contacts;
@property (readonly, copy) NSArray *contacts;
@end

/* The response to a start audio call intent. */
@interface INStartAudioCallIntentResponse : INIntentResponse
- (instancetype)initWithCode:(INStartAudioCallIntentResponseCode)code userActivity:(NSUserActivity *)userActivity;
@property (readonly) INStartAudioCallIntentResponseCode code;
@end

/* An intent that starts a video call. */
@interface INStartVideoCallIntent : INIntent
- (instancetype)initWithContacts:(NSArray *)contacts;
@property (readonly, copy) NSArray *contacts;
@end

/* The response to a start video call intent. */
@interface INStartVideoCallIntentResponse : INIntentResponse
- (instancetype)initWithCode:(INStartVideoCallIntentResponseCode)code userActivity:(NSUserActivity *)userActivity;
@property (readonly) INStartVideoCallIntentResponseCode code;
@end
