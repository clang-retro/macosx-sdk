/*
 * INIntent.h: the base classes of an intent and of its response, the
 * interaction that records them, and the extension classes.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Intents documentation.
 */
#import <Intents/INPerson.h>

/* The base class of all intents. */
@interface INIntent : NSObject <NSCopying, NSSecureCoding>
@property (readonly) NSString *identifier;
@property (copy) NSString *intentDescription;
@property (copy) NSString *suggestedInvocationPhrase;
- (INImage *)imageForParameterNamed:(NSString *)parameterName;
- (void)setImage:(INImage *)image forParameterNamed:(NSString *)parameterName;
@end

/* The base class of all intent responses. */
@interface INIntentResponse : NSObject <NSCopying, NSSecureCoding>
@property (strong) NSUserActivity *userActivity;
@end

/* The direction of an interaction. */
enum {
	INInteractionDirectionUnspecified = 0,
	INInteractionDirectionOutgoing = 1,
	INInteractionDirectionIncoming = 2
};
typedef NSInteger INInteractionDirection;

/* The state of the handling of an intent. */
enum {
	INIntentHandlingStatusUnspecified = 0,
	INIntentHandlingStatusReady = 1,
	INIntentHandlingStatusInProgress = 2,
	INIntentHandlingStatusSuccess = 3,
	INIntentHandlingStatusFailure = 4,
	INIntentHandlingStatusDeferredToApplication = 5
};
typedef NSInteger INIntentHandlingStatus;

/* An intent, its response and when they occurred. */
@interface INInteraction : NSObject <NSSecureCoding, NSCopying>
- (instancetype)initWithIntent:(INIntent *)intent response:(INIntentResponse *)response;
- (void)donateInteractionWithCompletion:(void (^)(NSError *error))completion;
+ (void)deleteAllInteractionsWithCompletion:(void (^)(NSError *error))completion;
+ (void)deleteInteractionsWithIdentifiers:(NSArray *)identifiers completion:(void (^)(NSError *error))completion;
+ (void)deleteInteractionsWithGroupIdentifier:(NSString *)groupIdentifier completion:(void (^)(NSError *error))completion;
@property (readonly, copy) INIntent *intent;
@property (readonly, copy) INIntentResponse *intentResponse;
@property (readonly) INIntentHandlingStatus intentHandlingStatus;
@property INInteractionDirection direction;
@property (copy) NSDateInterval *dateInterval;
@property (copy) NSString *identifier;
@property (copy) NSString *groupIdentifier;
@end

/* The protocol that gives the handler of an intent. */
@protocol INIntentHandlerProviding <NSObject>
- (id)handlerForIntent:(INIntent *)intent;
@end

/* The principal class of an Intents extension. */
@interface INExtension : NSObject <INIntentHandlerProviding>
@end

/* The permission of the app to use Siri. */
enum {
	INSiriAuthorizationStatusNotDetermined = 0,
	INSiriAuthorizationStatusRestricted = 1,
	INSiriAuthorizationStatusDenied = 2,
	INSiriAuthorizationStatusAuthorized = 3
};
typedef NSInteger INSiriAuthorizationStatus;

/* The Siri settings of the app. */
@interface INPreferences : NSObject
+ (INSiriAuthorizationStatus)siriAuthorizationStatus;
+ (void)requestSiriAuthorization:(void (^)(INSiriAuthorizationStatus status))handler;
+ (NSString *)siriLanguageCode;
@end
