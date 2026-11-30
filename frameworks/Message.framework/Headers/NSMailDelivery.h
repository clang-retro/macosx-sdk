/*
 * NSMailDelivery.h: send mail from a program, with the mail settings
 * of the user.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Message framework documentation.
 */
#import <Foundation/Foundation.h>

/* The formats of a message. */
extern NSString *NSASCIIMailFormat;
extern NSString *NSMIMEMailFormat;

/* The delivery protocols. */
extern NSString *NSSMTPDeliveryProtocol;
extern NSString *NSSendmailDeliveryProtocol;

@interface NSMailDelivery : NSObject
/* Return YES when the user has set up a mail account. */
+ (BOOL)hasDeliveryClassBeenConfigured;
/* Send a message with the headers of the dictionary (keys "To",
   "Subject" and the others). */
+ (BOOL)deliverMessage:(NSAttributedString *)messageBody headers:(NSDictionary *)messageHeaders format:(NSString *)messageFormat protocol:(NSString *)deliveryProtocol;
/* Send a plain text message. */
+ (BOOL)deliverMessage:(NSString *)messageBody subject:(NSString *)messageSubject to:(NSString *)destinationAddress;
@end
