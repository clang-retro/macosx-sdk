/*
 * NSInputServer.h: the server side of a Cocoa input method.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Application Kit documentation.
 */
#import <Foundation/NSObject.h>
#import <Foundation/NSGeometry.h>
#import <Foundation/NSRange.h>
#import <AppKit/AppKitDefines.h>

@class NSString;

/* The messages that an input server gets from the clients. */
@protocol NSInputServiceProvider
- (void)insertText:(id)string client:(id)sender;
- (void)doCommandBySelector:(SEL)selector client:(id)sender;
- (void)markedTextAbandoned:(id)sender;
- (void)markedTextSelectionChanged:(NSRange)newSel client:(id)sender;
- (void)terminate:(id)sender;
- (BOOL)canBeDisabled;
- (BOOL)wantsToInterpretAllKeystrokes;
- (BOOL)wantsToHandleMouseEvents;
- (BOOL)wantsToDelayTextChangeNotifications;
- (void)inputClientBecomeActive:(id)sender;
- (void)inputClientResignActive:(id)sender;
- (void)inputClientEnabled:(id)sender;
- (void)inputClientDisabled:(id)sender;
- (void)activeConversationWillChange:(id)sender fromOldConversation:(long)oldConversation;
- (void)activeConversationChanged:(id)sender toNewConversation:(long)newConversation;
@end

/* The mouse events that an input server gets from the clients. */
@protocol NSInputServerMouseTracker
- (BOOL)mouseDownOnCharacterIndex:(unsigned)index atCoordinate:(NSPoint)point withModifier:(unsigned int)flags client:(id)sender;
- (BOOL)mouseDraggedOnCharacterIndex:(unsigned)index atCoordinate:(NSPoint)point withModifier:(unsigned int)flags client:(id)sender;
- (void)mouseUpOnCharacterIndex:(unsigned)index atCoordinate:(NSPoint)point withModifier:(unsigned int)flags client:(id)sender;
@end

/* The connection of an input server. It sends the messages of the
   clients to its delegate. */
@interface NSInputServer : NSObject <NSInputServiceProvider, NSInputServerMouseTracker> {
@private
	void *_retro_NSInputServer_reserved[2];
}
- (id)initWithDelegate:(id)delegate name:(NSString *)name;
@end
