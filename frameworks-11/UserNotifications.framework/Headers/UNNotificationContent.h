/*
 * UNNotificationContent.h: the text, sound, badge and attachments of a
 * notification.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published UserNotifications documentation.
 */
#import <Foundation/Foundation.h>
#import <UserNotifications/UNError.h>

@class UNNotificationSound;

/* A file (an image, a sound or a movie) that shows with a notification. */
@interface UNNotificationAttachment : NSObject <NSCopying, NSSecureCoding>
@property (nonatomic, readonly, copy) NSString *identifier;
@property (nonatomic, readonly, copy) NSURL *URL;
@property (nonatomic, readonly, copy) NSString *type;
+ (instancetype)attachmentWithIdentifier:(NSString *)identifier URL:(NSURL *)URL
		options:(NSDictionary *)options error:(NSError **)error;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end

/* The keys of the options of attachmentWithIdentifier:URL:options:error:. */
UN_EXTERN NSString * const UNNotificationAttachmentOptionsTypeHintKey;
UN_EXTERN NSString * const UNNotificationAttachmentOptionsThumbnailHiddenKey;
UN_EXTERN NSString * const UNNotificationAttachmentOptionsThumbnailClippingRectKey;
UN_EXTERN NSString * const UNNotificationAttachmentOptionsThumbnailTimeKey;

/* The contents of a notification. The object cannot change. */
@interface UNNotificationContent : NSObject <NSCopying, NSMutableCopying, NSSecureCoding>
@property (nonatomic, readonly, copy) NSArray *attachments;
@property (nonatomic, readonly, copy) NSNumber *badge;
@property (nonatomic, readonly, copy) NSString *body;
@property (nonatomic, readonly, copy) NSString *categoryIdentifier;
@property (nonatomic, readonly, copy) UNNotificationSound *sound;
@property (nonatomic, readonly, copy) NSString *subtitle;
@property (nonatomic, readonly, copy) NSString *threadIdentifier;
@property (nonatomic, readonly, copy) NSString *title;
@property (nonatomic, readonly, copy) NSDictionary *userInfo;
@end

/* The contents of a notification that you can change. */
@interface UNMutableNotificationContent : UNNotificationContent
@property (nonatomic, copy) NSArray *attachments;
@property (nonatomic, copy) NSNumber *badge;
@property (nonatomic, copy) NSString *body;
@property (nonatomic, copy) NSString *categoryIdentifier;
@property (nonatomic, copy) UNNotificationSound *sound;
@property (nonatomic, copy) NSString *subtitle;
@property (nonatomic, copy) NSString *threadIdentifier;
@property (nonatomic, copy) NSString *title;
@property (nonatomic, copy) NSDictionary *userInfo;
@end

/* The sound that plays when a notification arrives. */
@interface UNNotificationSound : NSObject <NSCopying, NSSecureCoding>
+ (instancetype)defaultSound;
+ (instancetype)soundNamed:(NSString *)name;
- (instancetype)init UNAVAILABLE_ATTRIBUTE;
@end
