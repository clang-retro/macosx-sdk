/*
 * IMKInputController.h: the controller object that an input method
 * makes for each input session of a client.
 * Part of clang-retro macosx-sdk (Apache-2.0 WITH LLVM-exception).
 * Written from the published Input Method Kit documentation. The
 * clients are of type id here; they obey the IMKTextInput protocol.
 */
#import <Cocoa/Cocoa.h>
#import <InputMethodKit/IMKServer.h>

/* The keys of the dictionary that a menu command gets. */
extern NSString *const kIMKCommandMenuItemName;
extern NSString *const kIMKCommandClientName;

@protocol IMKStateSetting
- (void)activateServer:(id)sender;
- (void)deactivateServer:(id)sender;
- (id)valueForTag:(long)tag client:(id)sender;
- (void)setValue:(id)value forTag:(long)tag client:(id)sender;
- (NSDictionary *)modes:(id)sender;
- (NSUInteger)recognizedEvents:(id)sender;
- (void)showPreferences:(id)sender;
@end

@protocol IMKMouseHandling
- (BOOL)mouseDownOnCharacterIndex:(NSUInteger)index coordinate:(NSPoint)point
                     withModifier:(NSUInteger)flags
                 continueTracking:(BOOL *)keepTracking client:(id)sender;
- (BOOL)mouseUpOnCharacterIndex:(NSUInteger)index coordinate:(NSPoint)point
                   withModifier:(NSUInteger)flags client:(id)sender;
- (BOOL)mouseMovedOnCharacterIndex:(NSUInteger)index coordinate:(NSPoint)point
                      withModifier:(NSUInteger)flags client:(id)sender;
@end

/* The methods that an input controller can implement to get text input. */
@interface NSObject (IMKServerInput)
- (BOOL)inputText:(NSString *)string key:(NSInteger)keyCode
        modifiers:(NSUInteger)flags client:(id)sender;
- (BOOL)inputText:(NSString *)string client:(id)sender;
- (BOOL)handleEvent:(NSEvent *)event client:(id)sender;
- (BOOL)didCommandBySelector:(SEL)aSelector client:(id)sender;
- (id)composedString:(id)sender;
- (NSAttributedString *)originalString:(id)sender;
- (void)commitComposition:(id)sender;
- (NSArray *)candidates:(id)sender;
@end

@interface IMKInputController : NSObject <IMKStateSetting, IMKMouseHandling> {
@private
    id _private;
}
- (id)initWithServer:(IMKServer *)server delegate:(id)delegate
              client:(id)inputClient;
- (void)updateComposition;
- (void)cancelComposition;
- (NSMutableDictionary *)compositionAttributesAtRange:(NSRange)range;
- (NSRange)selectionRange;
- (NSRange)replacementRange;
- (NSDictionary *)markForStyle:(NSInteger)style atRange:(NSRange)range;
- (void)doCommandBySelector:(SEL)aSelector
          commandDictionary:(NSDictionary *)infoDictionary;
- (void)hidePalettes;
- (NSMenu *)menu;
- (id)delegate;
- (void)setDelegate:(id)newDelegate;
- (IMKServer *)server;
- (id)client;
- (void)inputControllerWillClose;
- (void)annotationSelected:(NSAttributedString *)annotationString
              forCandidate:(NSAttributedString *)candidateString;
- (void)candidateSelectionChanged:(NSAttributedString *)candidateString;
- (void)candidateSelected:(NSAttributedString *)candidateString;
@end
