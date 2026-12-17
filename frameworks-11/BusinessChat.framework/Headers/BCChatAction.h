/*
 * BCChatAction.h: starts a Business Chat conversation in Messages
 * (macOS 10.13.4 and later).
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Business Chat documentation.
 */
#import <Foundation/Foundation.h>

typedef NSString *BCParameterName;

extern BCParameterName const BCParameterNameIntent;
extern BCParameterName const BCParameterNameGroup;
extern BCParameterName const BCParameterNameBody;

/* The object that opens a conversation with a business. */
@interface BCChatAction : NSObject
+ (void)openTranscript:(NSString *)businessIdentifier intentParameters:(NSDictionary *)intentParameters;
@end
