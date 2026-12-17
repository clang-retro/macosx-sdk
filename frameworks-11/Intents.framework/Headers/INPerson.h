/*
 * INPerson.h: a person, the handle that reaches the person, a
 * speakable string and an image.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Intents documentation.
 */
#import <Intents/IntentsDefines.h>

/* The kind of a person handle. */
enum {
	INPersonHandleTypeUnknown = 0,
	INPersonHandleTypeEmailAddress = 1,
	INPersonHandleTypePhoneNumber = 2
};
typedef NSInteger INPersonHandleType;

INTENTS_EXTERN NSString * const INPersonHandleLabelHome;
INTENTS_EXTERN NSString * const INPersonHandleLabelWork;
INTENTS_EXTERN NSString * const INPersonHandleLabelMobile;

/* A string that Siri can say and recognize. */
@interface INSpeakableString : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithVocabularyIdentifier:(NSString *)vocabularyIdentifier
		spokenPhrase:(NSString *)spokenPhrase pronunciationHint:(NSString *)pronunciationHint;
- (instancetype)initWithSpokenPhrase:(NSString *)spokenPhrase;
@property (readonly) NSString *spokenPhrase;
@property (readonly) NSString *pronunciationHint;
@property (readonly) NSString *vocabularyIdentifier;
@end

/* An image. */
@interface INImage : NSObject <NSCopying, NSSecureCoding>
+ (instancetype)imageNamed:(NSString *)name;
+ (instancetype)imageWithImageData:(NSData *)imageData;
+ (instancetype)imageWithURL:(NSURL *)URL;
@end

/* A way to reach a person, such as an email address. */
@interface INPersonHandle : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithValue:(NSString *)value type:(INPersonHandleType)type;
- (instancetype)initWithValue:(NSString *)value type:(INPersonHandleType)type label:(NSString *)label;
@property (readonly, copy) NSString *value;
@property (readonly) INPersonHandleType type;
@property (readonly, copy) NSString *label;
@end

/* A person. */
@interface INPerson : NSObject <NSCopying, NSSecureCoding>
- (instancetype)initWithPersonHandle:(INPersonHandle *)personHandle
		nameComponents:(NSPersonNameComponents *)nameComponents displayName:(NSString *)displayName
		image:(INImage *)image contactIdentifier:(NSString *)contactIdentifier
		customIdentifier:(NSString *)customIdentifier;
@property (readonly, copy) INPersonHandle *personHandle;
@property (readonly, copy) NSPersonNameComponents *nameComponents;
@property (readonly, copy) NSString *displayName;
@property (readonly, copy) INImage *image;
@property (readonly, copy) NSString *contactIdentifier;
@property (readonly, copy) NSString *customIdentifier;
@property (readonly, copy) NSArray *aliases;
@end
